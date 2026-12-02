# Programare orientată pe evenimente

- [Programare orientată pe evenimente](#programare-orientată-pe-evenimente)
  - [Noțiuni de bază](#noțiuni-de-bază)
  - [Arhitectura aplicației](#arhitectura-aplicației)
    - [Transmiterea datelor în eveniment](#transmiterea-datelor-în-eveniment)
    - [Coada de evenimente thread-safe](#coada-de-evenimente-thread-safe)
    - [Handler-e moderne cu `std::function` și lambda](#handler-e-moderne-cu-stdfunction-și-lambda)
  - [Șabloane de proiectare asociate](#șabloane-de-proiectare-asociate)
  - [Evenimentele în dezvoltarea jocurilor](#evenimentele-în-dezvoltarea-jocurilor)
  - [Exemplu](#exemplu)
  - [Biblioteci și framework-uri](#biblioteci-și-framework-uri)
  - [Întrebări de autoevaluare](#întrebări-de-autoevaluare)
  - [Bibliografie](#bibliografie)

## Noțiuni de bază

Un sistem informațional poate fi privit ca un obiect care are stare și comportament. Starea sistemului este determinată de un set de valori (atribute) care îl descriu. Comportamentul sistemului este definit de acțiunile ce pot fi efectuate asupra acestuia.

Schimbarea stării unui obiect se numește __eveniment__. În urma unui eveniment se generează un mesaj care conține informații despre evenimentul produs și care poate fi procesat de sistem. Adesea, termenii "eveniment" și "mesaj" sunt folosiți ca sinonime.

Evenimentele inițiate de factori externi se numesc __evenimente externe__, iar cele inițiate de sistem — __evenimente interne__.

Sistemul reacționează la mesajele despre evenimente prin metode speciale numite __handler-e de evenimente__ (en. _event handler_).

__Programarea orientată pe evenimente__ (sau __event-driven programming__) este o paradigmă de programare în care accentul cade pe tratarea evenimentelor. O aplicație scrisă în acest stil este compusă dintr-un set de handler-e de evenimente care sunt apelate la apariția anumitor evenimente.

Programarea orientată pe evenimente presupune împărțirea aplicației în componente independente, fiecare responsabilă de tratarea unui anumit eveniment. Aceste componente pot rula în fire de execuție diferite și pot comunica între ele prin evenimente.

Acest model simplifică dezvoltarea și mentenanța aplicației, deoarece fiecare handler de eveniment poate fi implementat ca o funcție sau metodă separată.

## Arhitectura aplicației

Programarea orientată pe evenimente este larg folosită în interfețele grafice, deoarece permite reacția la acțiunile utilizatorului. Într-o interfață grafică, evenimentele pot fi asociate cu diverse elemente (butoane, câmpuri de text, meniuri etc.), fiecare generând evenimente la care trebuie să reacționeze handler-ele corespunzătoare.

Acest model permite separarea logicii aplicației în componente independente, fiecare responsabilă de tratarea unui anumit eveniment. Astfel, dezvoltarea și mentenanța devin mai simple.

Arhitectura de bază a unei aplicații orientate pe evenimente include următoarele componente:

- __Eveniment__ (en. _event_) — un mesaj semnal care este transmis sistemului și poate fi procesat. Evenimentul conține informații despre tipul său și date suplimentare necesare procesării.

Cel mai simplu mod de a defini evenimentele este folosirea unui enum pentru toate tipurile posibile. De exemplu, pentru o interfață grafică:

```cpp
enum class EventType {
    NoEvent,
    ButtonClick,
    MouseMove,
    KeyPress
};

struct Event {
    EventType type;
    // date suplimentare
};
```

Evenimentele mai complexe pot conține date suplimentare, de exemplu, despre obiectul care a generat evenimentul.

- __Sursă de eveniment__ (en. _event source_) — obiectul care generează evenimente. Poate fi un element de interfață (buton, câmp de text) sau o altă componentă (socket de rețea, descriptor de fișier).
- __Coada de evenimente__ (en. _event queue_) — structură de date unde sunt stocate evenimentele ce așteaptă procesare. Coada permite separarea generării de evenimente de procesarea lor.

O implementare simplă a cozii de evenimente este o coadă FIFO (First-In-First-Out):

```cpp
class EventQueue {
    std::deque<Event> events;
public:
    void Push(const Event& event) {
        events.push_back(event);
    }

    Event Pop() {
        if(events.empty()) {
            return Event{EventType::NoEvent};
        }
        Event event = events.front();
        events.pop_front();
        return event;
    }
};
```

- __Handler de eveniment__ (en. _event handler_) — funcția sau metoda apelată la apariția unui anumit eveniment. Handler-ul execută acțiunile necesare ca răspuns la eveniment.

De obicei se definește o interfață pentru handler-ul de eveniment:

```cpp
struct EventHandler {
    virtual void operator()(const Event& event) = 0;
    virtual ~EventHandler() = default;
};
```

Handler-ele pot fi și metode de clasă; în acest caz, obiectul trebuie să verifice periodic coada de evenimente și să apeleze handler-ul potrivit.

- __Dispatcher de evenimente__ (en. _event dispatcher_) — componenta care generează evenimente și le adaugă în coadă, asociind sursele de evenimente cu handler-ele potrivite.

O implementare simplă a dispatcher-ului poate folosi o mapare între tipuri de evenimente și handler-ele lor sau un `switch`:

```cpp
std::shared_ptr<EventHandler> buttonClickHandler;
std::shared_ptr<EventHandler> mouseMoveHandler;
std::shared_ptr<EventHandler> keyPressHandler;

void DispatchEvent(const Event& event) {
    switch (event.type) {
        case EventType::ButtonClick:
            if (buttonClickHandler) (*buttonClickHandler)(event);
            break;
        case EventType::MouseMove:
            if (mouseMoveHandler) (*mouseMoveHandler)(event);
            break;
        case EventType::KeyPress:
            if (keyPressHandler) (*keyPressHandler)(event);
            break;
        case EventType::NoEvent:
            break;
    }
}
```

- __Bucla de evenimente__ (en. _event loop_) — ciclul principal al aplicației, care extrage evenimentele din coadă și le transmite handler-elor potrivite.

De obicei, bucla de evenimente este un ciclu controlat de un fanion (flag) care poate fi oprit la închiderea aplicației:

```cpp
EventQueue eventQueue;
bool isRunning = true;

void EventLoop() {
    while (isRunning) {
        Event event = eventQueue.Pop();
        DispatchEvent(event);
    }
}
```

### Transmiterea datelor în eveniment

În aplicațiile reale, un eveniment trebuie să transporte și date specifice (en. _payload_), de exemplu coordonatele cursorului, tasta apăsată sau obiectul care a generat evenimentul. În C++ există mai multe abordări uzuale:

- __`std::variant`__ — stocare type-safe a unor tipuri diferite de date în aceeași structură:

```cpp
struct MouseData { int x; int y; };
struct KeyData { int keyCode; };

struct Event {
    EventType type;
    std::variant<std::monostate, MouseData, KeyData> data;
};
```

- __`union`__ — abordare clasică cu amprentă minimă de memorie (folosită, de exemplu, în biblioteci C precum SDL);
- __Pointer către sursă__ — util atunci când handler-ul trebuie să interogheze sau să modifice direct obiectul generator.

### Coada de evenimente thread-safe

Deoarece sursele de evenimente (ex. firul de rețea, firul de intrare, logica AI) pot rula în fire de execuție diferite față de bucla de evenimente, coada trebuie protejată cu un `std::mutex`:

```cpp
class ThreadSafeEventQueue {
    std::deque<Event> events;
    std::mutex mtx;
public:
    void Push(const Event& event) {
        std::lock_guard<std::mutex> lock(mtx);
        events.push_back(event);
    }

    Event Pop() {
        std::lock_guard<std::mutex> lock(mtx);
        if (events.empty()) {
            return Event{EventType::NoEvent};
        }
        Event event = events.front();
        events.pop_front();
        return event;
    }
};
```

Pentru a evita consumul inutil de procesor (_busy-waiting_) atunci când coada este goală, în bucla de evenimente se folosește fie o pauză scurtă (`std::this_thread::sleep_for`), fie o variabilă de condiție (`std::condition_variable`) care trezește bucla doar la apariția unui nou eveniment.

### Handler-e moderne cu `std::function` și lambda

În C++ modern, în locul definirii unei clase derivate pentru fiecare eveniment, se poate folosi `std::function` împreună cu expresii lambda:

```cpp
using HandlerFn = std::function<void(const Event&)>;
std::map<EventType, std::vector<HandlerFn>> listeners;

void Subscribe(EventType type, HandlerFn fn) {
    listeners[type].push_back(std::move(fn));
}
```

Această abordare permite și __subscrierea mai multor handler-e__ la același tip de eveniment.

## Șabloane de proiectare asociate

Programarea orientată pe evenimente se bazează pe câteva șabloane de proiectare clasice (GoF):

- __Observer__ (Observator) — un obiect (_subject_) notifică automat o listă de observatori abonați atunci când starea sa se modifică;
- __Command__ (Comandă) — încapsulează o cerere sau o acțiune ca obiect, permițând punerea în coadă, amânarea sau anularea (_undo_) operațiilor;
- __Mediator / Event Bus__ — centralizează comunicarea între componente prin evenimente, eliminând dependențele directe dintre acestea.

## Evenimentele în dezvoltarea jocurilor

În motoarele de jocuri, procesarea evenimentelor este integrată direct în __bucla jocului__ (en. _game loop_):

```cpp
while (isRunning) {
    ProcessEvents(); // citirea și tratarea evenimentelor de intrare/sistem
    Update(dt);      // actualizarea fizicii, AI-ului și stării jocului
    Render();        // desenarea cadrului curent
}
```

Evenimentele tipice într-un joc includ:

- __evenimente de intrare__ — apăsarea tastelor, mișcarea mouse-ului, acțiuni de gamepad;
- __evenimente de fizică și coliziuni__ — intrarea într-un trigger, impactul unui proiectil;
- __evenimente de gameplay__ — scăderea vieții, colectarea unui obiect, finalizarea unui nivel;
- __evenimente de sistem__ — redimensionarea ferestrei, pierderea focusului, închiderea jocului.

## Exemplu

Să considerăm un sistem cu o pisică virtuală. Pisica poate genera următoarele evenimente:

- __îi este foame__ — pisica vrea să mănânce;
- __vrea să fie mângâiată__ — pisica vrea atenție și joacă;
- __s-a săturat__ — pisica vrea să doarmă.

Utilizatorul poate genera următoarele evenimente:

- __hrănește pisica__ — utilizatorul hrănește pisica;
- __mângâie pisica__ — utilizatorul mângâie pisica;
- __ieșire din sistem__ — utilizatorul închide aplicația.

Evenimentele sunt generate de pisică și de utilizator și sunt adăugate în coada de evenimente. Sistemul de procesare extrage evenimentele și le transmite handler-elor potrivite.

```cpp
enum class EventType {
    NoEvent,
    CatHungry,
    CatWantsToPlay,
    CatSleepy,
    FeedCat,
    PetCat,
    SystemExit
};

struct Event {
    EventType type;
    // date suplimentare
};
```

Handler-ele pot fi implementate astfel:

```cpp
struct EventHandler {
    virtual void operator()(const Event& event) = 0;
    virtual ~EventHandler() = default;
};

struct CatHungryHandler : public EventHandler {
    void operator()(const Event& event) override { /* tratarea evenimentului */ }
};

struct CatWantsToPlayHandler : public EventHandler {
    void operator()(const Event& event) override { /* tratarea evenimentului */ }
};

struct CatSleepyHandler : public EventHandler {
    void operator()(const Event& event) override { /* tratarea evenimentului */ }
};

struct FeedCatHandler : public EventHandler {
    void operator()(const Event& event) override { /* tratarea evenimentului */ }
};

struct PetCatHandler : public EventHandler {
    void operator()(const Event& event) override { /* tratarea evenimentului */ }
};

struct SystemExitHandler : public EventHandler {
    bool& isRunning;
    explicit SystemExitHandler(bool& running) : isRunning(running) {}
    void operator()(const Event& event) override { isRunning = false; }
};
```

Utilizarea unui fanion `isRunning` este preferabilă apelului direct `exit(0)`, deoarece permite ieșirea naturală din buclă și apelarea destructorilor obiectelor locale.

Fără un destructor virtual, la ștergerea prin `std::shared_ptr<EventHandler>` pot apărea scurgeri de memorie dacă clasa derivată alocă resurse.

Dispatcher-ul de evenimente poate fi implementat ca o mapare între tipuri de evenimente și handler-ele lor:

```cpp
EventQueue eventQueue;
bool isRunning = true;

std::map<EventType, std::shared_ptr<EventHandler>> eventHandlers = {
    {EventType::CatHungry, std::make_shared<CatHungryHandler>()},
    {EventType::CatWantsToPlay, std::make_shared<CatWantsToPlayHandler>()},
    {EventType::CatSleepy, std::make_shared<CatSleepyHandler>()},
    {EventType::FeedCat, std::make_shared<FeedCatHandler>()},
    {EventType::PetCat, std::make_shared<PetCatHandler>()},
    {EventType::SystemExit, std::make_shared<SystemExitHandler>(isRunning)}
};
```

Bucla de evenimente extrage evenimentele și le transmite handler-elor, verificând existența handler-ului în mapare (pentru a evita inserarea unei valori nule la `EventType::NoEvent`):

```cpp
void EventLoop() {
    while (isRunning) {
        Event event = eventQueue.Pop();
        auto it = eventHandlers.find(event.type);
        if (it != eventHandlers.end()) {
            (*it->second)(event);
        }
    }
}
```

Un exemplu complet, multi-threaded, pentru acest scenariu poate fi consultat în [`samples/34/events/main.cpp`](./samples/34/events/main.cpp).

Este important ca obiectele din program să nu interacționeze direct între ele, ci să genereze evenimente și să le transmită handler-elor potrivite. Astfel, se reduce gradul de cuplare între componente și se facilitează extinderea aplicației.

## Biblioteci și framework-uri

Există numeroase biblioteci și framework-uri care simplifică dezvoltarea aplicațiilor bazate pe evenimente. Dintre cele mai populare pentru interfețe grafice:

- __WinAPI__ — set de funcții pentru dezvoltarea aplicațiilor Windows (doar pentru Windows).
- __MFC__ — bibliotecă pentru interfețe grafice în C++ (doar pentru Windows).
- __Qt__ — framework cross-platform pentru interfețe grafice în C++.
- __GTK__ — bibliotecă pentru interfețe grafice în C.
- __wxWidgets__ — bibliotecă cross-platform pentru interfețe grafice în C++.
- __FLTK__ — bibliotecă cross-platform pentru interfețe grafice în C++.

Interacțiunea cu interfața grafică în aceste biblioteci se realizează prin programare orientată pe evenimente. Fiecare element (buton, câmp de text etc.) generează evenimente la care se poate reacționa prin definirea handler-elor corespunzătoare.

Pentru dezvoltarea jocurilor în C++, cele mai răspândite biblioteci cu suport pentru bucle și cozi de evenimente sunt:

- __SDL (Simple DirectMedia Layer)__ — bibliotecă cross-platform în C pentru grafică, audio și evenimente de intrare (`SDL_Event`, `SDL_PollEvent`);
- __SFML (Simple and Fast Multimedia Library)__ — bibliotecă orientată pe obiecte în C++ (`sf::Event`, `window.pollEvent()`);
- __GLFW__ — bibliotecă ușoară pentru crearea ferestrelor OpenGL/Vulkan și gestionarea evenimentelor de intrare prin callback-uri.

## Întrebări de autoevaluare

1. Care este diferența dintre un eveniment extern și un eveniment intern?
2. Ce rol are coada de evenimente (`EventQueue`) și de ce folosește de obicei politica FIFO?
3. De ce este necesar un destructor virtual în interfața `EventHandler` atunci când handler-ele sunt gestionate prin `std::shared_ptr`?
4. Cum se asigură siguranța la execuția pe mai multe fire (`thread-safety`) pentru coada de evenimente și cum se poate evita _busy-waiting_-ul?
5. Care sunt avantajele și dezavantajele utilizării `std::function` cu expresii lambda față de moștenirea unei clase de bază `EventHandler`?
6. Cum se integrează procesarea evenimentelor în bucla principală a unui joc (`Game Loop`)?

## Bibliografie

1. [Programare orientată pe evenimente, Wikipedia](https://ro.wikipedia.org/wiki/Programare_orientat%C4%83_pe_evenimente)
2. Fowler M. _Patterns of Enterprise Application Architecture._ Addison-Wesley. (2002)
3. Gamma E., Helm R., Johnson R., Vlissides J. _Design Patterns: Elements of Reusable Object-Oriented Software._ Addison-Wesley. (1994)
4. Nystrom R. _Game Programming Patterns_ (capitolele _Event Queue_ și _Observer_). Genever Benning. (2014)
5. [Windows API, Microsoft](https://docs.microsoft.com/en-us/windows/win32/apiindex/windows-api-list)
6. [MFC, Microsoft](https://docs.microsoft.com/en-us/cpp/mfc/mfc-desktop-applications)
7. [Qt, Qt Project](https://www.qt.io/)
8. [GTK, GTK](https://www.gtk.org/)
9. [wxWidgets, wxWidgets](https://www.wxwidgets.org/)
10. [FLTK, FLTK](https://www.fltk.org/)
11. [SDL, Simple DirectMedia Layer](https://www.libsdl.org/)
12. [SFML, Simple and Fast Multimedia Library](https://www.sfml-dev.org/)
