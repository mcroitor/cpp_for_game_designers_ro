# Programare orientată pe evenimente

## Slide 1. Programare orientată pe evenimente

```slide:title
+----------------------------------------------------------------+
|                                                                |
|                                                                |
|                                                                |
|                                                                |
|               =Programare orientată pe evenimente              |
|                                                                |
|                                                                |
|                                                                |
+----------------------------------------------------------------+
|                                                                |
|                        >>Curs: Programare în limbajul C++      |
|                        >>Specializarea: Dezvoltarea jocurilor  |
|                                                                |
+----------------------------------------------------------------+
```

__Comment:__ Bun venit la lecția dedicată programării orientate pe evenimente (event-driven programming). Această paradigmă stă la baza interfețelor grafice moderne, a motoarelor de jocuri și a sistemelor interactive, permițând aplicațiilor să reacționeze eficient la acțiunile utilizatorului și la schimbările interne de stare.

## Slide 2. Cuprinsul lecției

```slide:content
+----------------------------------------------------------------+
| Cuprins                                                        |
|                                                                |
+----------------------------------------------------------------+
| 1. Noțiuni de bază                                             |
| 2. Arhitectura aplicației orientate pe evenimente              |
| 3. Exemplu practic: Pisica virtuală                            |
| 4. Biblioteci și framework-uri                                 |
| 5. Bibliografie                                                |
|                                                                |
| Obiectiv:                                                      |
| - Înțelegerea decuplării componentelor prin evenimente         |
| - Proiectarea unei bucle de evenimente în C++                  |
|                                                                |
+----------------------------------------------------------------+
```

__Comment:__ În această lecție vom parcurge cinci direcții principale: mai întâi conceptele fundamentale (stare, eveniment, mesaj, handler), apoi arhitectura standard a unei aplicații bazate pe evenimente în C++. Vom analiza un exemplu complet cu o pisică virtuală, vom trece în revistă bibliotecile GUI populare și vom încheia cu referințele bibliografice.

## Slide 3. Noțiuni de bază

```slide:section
+----------------------------------------------------------------+
|                                                                |
|   +--------------------------------------------------------+   |
|   |                                                        |   |
|   |                                                        |   |
|   |                                                        |   |
|   |                   =1. Noțiuni de bază                  |   |
|   |                                                        |   |
|   |                                                        |   |
|   |                                                        |   |
|   +--------------------------------------------------------+   |
|   |            >>De la stare și mesaj la reacție           |   |
|   +--------------------------------------------------------+   |
|                                                                |
+----------------------------------------------------------------+
```

__Comment:__ Să începem cu noțiunile teoretice de bază care definesc un sistem orientat pe evenimente.

## Slide 4. Sistem, stare și eveniment

```slide:content
+----------------------------------------------------------------+
| Sistem, stare și eveniment                                     |
|                                                                |
+----------------------------------------------------------------+
| Sistem informațional:                                          |
| - Stare: set de valori (atribute) care îl descriu              |
| - Comportament: acțiunile posibile asupra sistemului           |
|                                                                |
| Eveniment vs Mesaj:                                            |
| - Eveniment: schimbarea stării unui obiect                     |
| - Mesaj: informația generată despre eveniment                  |
| - Handler: metodă specială care reacționează la eveniment      |
|                                                                |
|                                                                |
+----------------------------------------------------------------+
```

__Comment:__ Un sistem informațional poate fi privit ca un obiect cu stare și comportament. Starea este descrisă de atributele sale, iar comportamentul de acțiunile care pot fi efectuate asupra lui. Când starea unui obiect se schimbă, are loc un eveniment, în urma căruia se generează un mesaj cu detalii despre acesta. În practică, termenii „eveniment” și „mesaj” sunt folosiți adesea ca sinonime. Sistemul răspunde prin funcții sau metode specializate numite handler-e de evenimente.

## Slide 5. Tipuri de evenimente și paradigmă

```slide:two-columns
+----------------------------------------------------------------+
| Tipuri de evenimente și paradigmă                              |
|                                                                |
+-----------------------------+----------------------------------+
| După origine:               | Avantajele paradigmei:           |
| - Evenimente externe:       | - Componente independente        |
|   inițiate de factori       | - Execuție pe fire diferite      |
|   externi (utilizator,      | - Comunicare prin evenimente     |
|   rețea, fișiere)           | - Dezvoltare simplificată        |
| - Evenimente interne:       | - Mentenanță mai ușoară          |
|   inițiate de sistem        | - Fiecare handler = o funcție    |
|                             |   sau metodă separată            |
|                             |                                  |
|                             |                                  |
+-----------------------------+----------------------------------+
```

__Comment:__ Evenimentele se împart în externe — declanșate de utilizator, rețea sau alte surse din afara aplicației — și interne — generate de logica proprie a sistemului. Programarea orientată pe evenimente împarte aplicația în componente independente, fiecare responsabilă de tratarea unui anumit tip de eveniment. Aceste componente pot rula în fire de execuție diferite și comunică prin evenimente, ceea ce simplifică mult dezvoltarea și mentenanța.

## Slide 6. Arhitectura aplicației

```slide:section
+----------------------------------------------------------------+
|                                                                |
|   +--------------------------------------------------------+   |
|   |                                                        |   |
|   |                                                        |   |
|   |                                                        |   |
|   |               =2. Arhitectura aplicației               |   |
|   |                                                        |   |
|   |                                                        |   |
|   |                                                        |   |
|   +--------------------------------------------------------+   |
|   |         >>Componentele unui sistem event-driven        |   |
|   +--------------------------------------------------------+   |
|                                                                |
+----------------------------------------------------------------+
```

__Comment:__ În continuare, vom analiza arhitectura de bază a unei aplicații orientate pe evenimente și modul în care fiecare componentă este modelată în C++.

## Slide 7. Componentele arhitecturii

```slide:content
+----------------------------------------------------------------+
| Componentele arhitecturii                                      |
|                                                                |
+----------------------------------------------------------------+
| Aplicații tipice: interfețe grafice (butoane, meniuri, text)   |
|                                                                |
| Cele 6 componente de bază:                                     |
| - Eveniment (event): mesaj semnal cu tip și date asociate      |
| - Sursă de eveniment (event source): cine generează            |
| - Coadă de evenimente (event queue): stocare FIFO              |
| - Handler de eveniment (event handler): cine procesează        |
| - Dispatcher: asociază evenimentul cu handler-ul potrivit      |
| - Bucla de evenimente (event loop): ciclul principal           |
|                                                                |
+----------------------------------------------------------------+
```

__Comment:__ Programarea orientată pe evenimente este larg utilizată în interfețele grafice, unde fiecare element (buton, câmp de text, meniu) generează evenimente la interacțiunea utilizatorului. Arhitectura standard cuprinde șase elemente esențiale: evenimentul propriu-zis, sursa de evenimente, coada de evenimente care decuplează producerea de procesare, handler-ele, dispatcher-ul și bucla principală de evenimente.

## Slide 8. Evenimentul în C++

```slide:content
+----------------------------------------------------------------+
| Definirea evenimentului în C++                                 |
|                                                                |
+----------------------------------------------------------------+
| ~~~cpp                                                         |
| enum class EventType {                                         |
|     NoEvent, ButtonClick, MouseMove, KeyPress                  |
| };                                                             |
| struct Event {                                                 |
|     EventType type;                                            |
|     // date suplimentare (ex. sursa evenimentului)             |
| };                                                             |
| ~~~                                                            |
|                                                                |
+----------------------------------------------------------------+
```

__Comment:__ Cel mai simplu mod de a defini evenimentele în C++ este utilizarea unui `enum class` pentru tipurile posibile de evenimente, alături de o structură `Event` care reține tipul și eventuale date suplimentare (cum ar fi coordonatele mouse-ului sau un pointer către obiectul sursă).

## Slide 9. Coada de evenimente

```slide:content
+----------------------------------------------------------------+
| Coada de evenimente (FIFO)                                     |
|                                                                |
+----------------------------------------------------------------+
| ~~~cpp                                                         |
| class EventQueue {                                             |
|     std::deque<Event> events;                                  |
| public:                                                        |
|     void Push(const Event& e) { events.push_back(e); }         |
|     Event Pop() {                                              |
|         if (events.empty()) return {EventType::NoEvent};       |
|         Event e = events.front(); events.pop_front(); return e;|
|     }                                                          |
| }; ~~~                                                         |
+----------------------------------------------------------------+
```

__Comment:__ Coada de evenimente stochează evenimentele în ordinea apariției (FIFO — First-In-First-Out) folosind `std::deque<Event>`. Aceasta permite separarea momentului în care evenimentul este generat de momentul în care este procesat. Dacă coada este goală, metoda `Pop()` returnează un eveniment special `EventType::NoEvent`.

## Slide 10. Handler-ul de evenimente

```slide:content
+----------------------------------------------------------------+
| Interfața EventHandler                                         |
|                                                                |
+----------------------------------------------------------------+
| - Funcție sau metodă apelată la apariția unui eveniment        |
| - Execută acțiunile de răspuns necesare                        |
| ~~~cpp                                                         |
| struct EventHandler {                                          |
|     virtual void operator()(const Event& event) = 0;           |
|     virtual ~EventHandler() = default;                         |
| };                                                             |
| ~~~                                                            |
|                                                                |
| Notă: poate fi și metodă de clasă apelată la verificare.       |
+----------------------------------------------------------------+
```

__Comment:__ Pentru a trata evenimentele în mod uniform și extensibil, definim o interfață abstractă `EventHandler` cu `operator()` pur virtual și un destructor virtual. Alternativ, handler-ele pot fi metode ale obiectelor care verifică periodic coada de evenimente.

## Slide 11. Dispatcher și Bucla de evenimente

```slide:two-columns
+----------------------------------------------------------------+
| Dispatcher și EventLoop                                        |
|                                                                |
+-----------------------------+----------------------------------+
| Dispatcher (switch):        | Bucla de evenimente:             |
| ~~~cpp                      | ~~~cpp                           |
| void Dispatch(Event e) {    | EventQueue eventQueue;           |
|   switch (e.type) {         | void EventLoop() {               |
|     case ButtonClick:       |     while (true) {               |
|       clickH(e); break;     |         Event e =                |
|     case MouseMove:         |             eventQueue.Pop();    |
|       moveH(e); break;      |         Dispatch(e);             |
|   }                         |     }                            |
| } ~~~                       | } ~~~                            |
+-----------------------------+----------------------------------+
```

__Comment:__ Dispatcher-ul asociază fiecare tip de eveniment cu handler-ul corespunzător, fie printr-un `switch`, fie printr-o structură de tip map. Bucla de evenimente (`EventLoop`) reprezintă ciclul principal al aplicației: extrage continuu evenimentele din coadă și le transmite către dispatcher până la închiderea programului.

## Slide 12. Exemplu practic: Pisica virtuală

```slide:section
+----------------------------------------------------------------+
|                                                                |
|   +--------------------------------------------------------+   |
|   |                                                        |   |
|   |                                                        |   |
|   |                                                        |   |
|   |             =3. Exemplu: Pisica virtuală               |   |
|   |                                                        |   |
|   |                                                        |   |
|   |                                                        |   |
|   +--------------------------------------------------------+   |
|   |         >>Decuplarea obiectelor prin evenimente        |   |
|   +--------------------------------------------------------+   |
|                                                                |
+----------------------------------------------------------------+
```

__Comment:__ Să vedem cum funcționează toate aceste componente împreună într-un exemplu complet: simularea unei pisici virtuale cu care interacționează utilizatorul.

## Slide 13. Evenimentele sistemului

```slide:two-columns
+----------------------------------------------------------------+
| Evenimentele pisicii și ale utilizatorului                     |
|                                                                |
+-----------------------------+----------------------------------+
| Evenimente pisică:          | Definire în C++:                 |
| - CatHungry (îi este foame) | ~~~cpp                           |
| - CatWantsToPlay (joacă)    | enum class EventType {           |
| - CatSleepy (vrea să doarmă)|     CatHungry, CatWantsToPlay,   |
|                             |     CatSleepy,                   |
| Evenimente utilizator:      |     FeedCat, PetCat,             |
| - FeedCat (hrănește)        |     SystemExit                   |
| - PetCat (mângâie)          | };                               |
| - SystemExit (ieșire)       | ~~~                              |
|                             |                                  |
+-----------------------------+----------------------------------+
```

__Comment:__ În acest sistem avem două surse de evenimente: pisica virtuală (care poate deveni flămândă, jucăușă sau somnoroasă) și utilizatorul (care o poate hrăni, mângâia sau poate ieși din aplicație). Toate aceste evenimente sunt modelate unitar în `EventType` și plasate în aceeași coadă de evenimente.

## Slide 14. Implementarea handler-elor

```slide:content
+----------------------------------------------------------------+
| Handler-e polimorfice în C++                                   |
|                                                                |
+----------------------------------------------------------------+
| ~~~cpp                                                         |
| struct CatHungryHandler : public EventHandler {                |
|     void operator()(const Event& e) override { /* ... */ }     |
| };                                                             |
| struct SystemExitHandler : public EventHandler {               |
|     void operator()(const Event& e) override { exit(0); }      |
| };                                                             |
| ~~~                                                            |
| Atenție: `virtual ~EventHandler() = default;` este obligatoriu |
| pentru a evita scurgerile de memorie cu `std::shared_ptr`.     |
+----------------------------------------------------------------+
```

__Comment:__ Fiecare eveniment are propria clasă handler derivată din `EventHandler`, suprascriind `operator()`. Este esențial să reținem regula de aur din C++: clasa de bază trebuie să aibă un destructor virtual; în caz contrar, gestionarea prin `std::shared_ptr<EventHandler>` poate duce la scurgeri de memorie dacă clasele derivate alocă resurse.

## Slide 15. Dispatcher cu std::map și EventLoop

```slide:content
+----------------------------------------------------------------+
| Mapare și procesare în buclă                                   |
|                                                                |
+----------------------------------------------------------------+
| ~~~cpp                                                         |
| using HPtr = std::shared_ptr<EventHandler>;                    |
| std::map<EventType, HPtr> handlers = {                         |
|   {EventType::CatHungry, std::make_shared<CatHungryHandler>()},|
|   {EventType::SystemExit, std::make_shared<ExitHandler>()}     |
| };                                                             |
| void EventLoop() {                                             |
|     while (true) {                                             |
|         Event e = eventQueue.Pop(); (*handlers[e.type])(e);    |
|     } } ~~~                                                    |
+----------------------------------------------------------------+
```

__Comment:__ Folosind un `std::map` între `EventType` și `std::shared_ptr<EventHandler>`, eliminăm instrucțiunile `switch` lungi și obținem o arhitectură ușor de extins. Cel mai important beneficiu este că obiectele nu interacționează direct între ele, ci doar generează evenimente, reducând gradul de cuplare al aplicației.

## Slide 16. Biblioteci și bibliografie

```slide:section
+----------------------------------------------------------------+
|                                                                |
|   +--------------------------------------------------------+   |
|   |                                                        |   |
|   |                                                        |   |
|   |                                                        |   |
|   |           =4. Biblioteci și bibliografie               |   |
|   |                                                        |   |
|   |                                                        |   |
|   |                                                        |   |
|   +--------------------------------------------------------+   |
|   |         >>Instrumente reale pentru aplicații GUI       |   |
|   +--------------------------------------------------------+   |
|                                                                |
+----------------------------------------------------------------+
```

__Comment:__ În ultima parte a lecției trecem în revistă principalele biblioteci și framework-uri care aplică această paradigmă în practică, precum și sursele bibliografice.

## Slide 17. Biblioteci și framework-uri GUI

```slide:content
+----------------------------------------------------------------+
| Biblioteci și framework-uri orientate pe evenimente            |
|                                                                |
+----------------------------------------------------------------+
| Pentru Windows:                                                |
| - WinAPI: set de funcții native pentru aplicații Windows       |
| - MFC: bibliotecă C++ pentru interfețe grafice pe Windows      |
|                                                                |
| Cross-platform:                                                |
| - Qt: framework C++ complet pentru interfețe grafice           |
| - GTK: bibliotecă populară pentru interfețe grafice în C       |
| - wxWidgets: bibliotecă C++ cross-platform pentru GUI          |
| - FLTK: bibliotecă C++ ușoară și cross-platform                |
|                                                                |
+----------------------------------------------------------------+
```

__Comment:__ În dezvoltarea aplicațiilor reale nu scriem întotdeauna bucla de evenimente de la zero. Biblioteci precum WinAPI și MFC (specifice Windows) sau Qt, GTK, wxWidgets și FLTK (cross-platform) oferă infrastructura completă de evenimente, unde fiecare buton sau câmp de text emite evenimente la care conectăm handler-ele noastre.

## Slide 18. Bibliografie

```slide:content
+----------------------------------------------------------------+
| Bibliografie                                                   |
|                                                                |
+----------------------------------------------------------------+
| 1. Programare orientată pe evenimente — Wikipedia              |
| 2. Fowler M., Patterns of Enterprise Application Architecture  |
| 3. Gamma E. et al., Design Patterns (GoF), 1994                |
| 4. Windows API — Microsoft Docs                                |
| 5. MFC — Microsoft Docs                                        |
| 6. Qt Project (qt.io)                                          |
| 7. GTK (gtk.org)                                               |
| 8. wxWidgets (wxwidgets.org)                                   |
| 9. FLTK (fltk.org)                                             |
|                                                                |
+----------------------------------------------------------------+
```

__Comment:__ Pentru aprofundare, consultați sursele din bibliografie: atât lucrările clasice de arhitectură și șabloane de proiectare (Fowler, Gamma et al.), cât și documentația oficială a framework-urilor GUI menționate.

## Slide 19. Întrebări?

```slide:section
+----------------------------------------------------------------+
|                                                                |
|   +--------------------------------------------------------+   |
|   |                                                        |   |
|   |                                                        |   |
|   |                                                        |   |
|   |             =Mulțumesc pentru atenție!                 |   |
|   |                                                        |   |
|   |                                                        |   |
|   |                                                        |   |
|   +--------------------------------------------------------+   |
|   |                                           >>Întrebări? |   |
|   +--------------------------------------------------------+   |
|                                                                |
+----------------------------------------------------------------+
```

__Comment:__ Vă mulțumesc pentru atenție! Dacă aveți întrebări despre evenimente, coada FIFO, handler-e sau modul de organizare a buclei de evenimente în C++, le putem discuta acum.
