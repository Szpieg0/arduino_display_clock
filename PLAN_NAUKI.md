# Plan nauki: programowanie i informatyka

> Poradnik powstał 11 grudnia 2026 r. na podstawie Twoich repozytoriów na GitHubie, Twoich odpowiedzi (technik mechatronik, 3–6 h nauki tygodniowo, interesują Cię serwery, bazy danych i backend, a później Xcode), podstawy programowej technikum i aktualnych programów Hack Club.
>
> Listy programów i ofert szybko się zmieniają. Rzeczy z datą sprawdzaj u źródła.
>
> Dwa kolejne poradniki: [czego uczą się klasy programistów i informatyków](PLAN_PROGRAMISTA_INFORMATYK.md) oraz [serwery, sieci, dyski i szyfrowanie](INFORMATYKA_W_PRAKTYCE.md).

## Spis treści

1. [Twój plan w skrócie](#1-twój-plan-w-skrócie)
2. [Gdzie jesteś teraz](#2-gdzie-jesteś-teraz)
3. [Jaki język wybrać](#3-jaki-język-wybrać)
4. [Plan na 12 miesięcy](#4-plan-na-12-miesięcy)
5. [Mapa umiejętności](#5-mapa-umiejętności)
6. [Czego uczą w technikum](#6-czego-uczą-w-technikum)
7. [Hack Club i YSWS](#7-hack-club-i-ysws)
8. [Twój sprzęt i konta](#8-twój-sprzęt-i-konta)
9. [Jak się uczyć i jak używać AI](#9-jak-się-uczyć-i-jak-używać-ai)
10. [Źródła](#10-źródła)
11. [Pierwszy tydzień](#11-pierwszy-tydzień)

---

## 1. Twój plan w skrócie

- **Główny język: Python.** Na nim nauczysz się klas i obiektów, baz danych i pisania backendu.
- **SQL od drugiego etapu.** To język baz danych. Używa go każdy backend, niezależnie od języka.
- **C++ zostaje przy Arduino i ESP32.** Już go znasz. Przećwiczysz na nim klasy, przerabiając swój zegar.
- **Swift mniej więcej za 8–9 miesięcy.** To ten „uniwersalny język ze składnią jak w C++", którego szukasz: klamry, `struct`, `class`, `switch`. Do tego Xcode i aplikacja na Twojego iPhone'a.
- **Serwer OMV to Twoje laboratorium.** Na nim nauczysz się Linuksa i Dockera, a potem uruchomisz własną bazę danych i API.
- **Projekt roku: domowa stacja pomiarowa.** Pomiary z Arduino lub ESP32 trafiają do Twojego API w Pythonie, potem do bazy PostgreSQL, a na końcu na wykres i do aplikacji na iPhone'a. Ten projekt łączy wszystko, czego się nauczysz.
- **Tempo:** 3–6 h tygodniowo to ok. 200–250 h w rok. To wystarczy na cztery etapy, jeśli będziesz systematyczny.
- **Hack Club:** jeden program YSWS na etap, dopasowany do tego, czego akurat się uczysz.

| Etap | Kiedy (orientacyjnie) | Czego się uczysz | Co masz na koniec |
|---|---|---|---|
| 1 | grudzień 2026 – luty 2027 | Python, klasy i obiekty, testy | 2–3 własne programy i zegar przerobiony na klasy |
| 2 | marzec – kwiecień 2027 | SQL i projektowanie baz danych | własna baza z danymi i zapytaniami |
| 3 | maj – sierpień 2027 | Linux, sieci, Docker, PostgreSQL, API w FastAPI | stacja pomiarowa działa na serwerze |
| 4 | wrzesień – grudzień 2027 | Swift, SwiftUI, Xcode | aplikacja na iPhone'a do Twojego API |

Przez cały rok, po trochu: C++ na Arduino, Git i algorytmy.

---

## 2. Gdzie jesteś teraz

Z `arduino_display_clock` i kilku Twoich innych repozytoriów widać, że umiesz więcej niż „podstawy".

### Co już robisz dobrze

- Piszesz nieblokujący kod: `millis()` zamiast `delay()` w pętli i odświeżanie ekranu tylko wtedy, gdy trzeba (`needsRefresh`).
- Dzielisz projekt na pliki, każdy ekran osobno.
- Obsługujesz błędy sieci: kilka serwerów NTP po kolei, ponawianie prób, komunikat „No data!".
- Pobierasz JSON z API przez HTTPS i go parsujesz. Rozumiesz NTP, I2C i czujniki.
- Hasło do Wi-Fi trzymasz w `secrets.h`, który jest w `.gitignore`. To bardzo dobry nawyk.
- Piszesz porządne README: zdjęcia, tabele, lista części, opis problemów i ich rozwiązań, licencja.
- Używasz gałęzi i Pull Requestów, a w projektach webowych także GitHub Actions i GitHub Pages.
- Miałeś już styczność z Pythonem (wątki, `subprocess`, wyrażenia regularne) i z JavaScriptem.
- Używasz AI świadomie: czytasz kod i starasz się go zrozumieć, zamiast go tylko wklejać.

### Co jest następnym krokiem

- **Klasy i obiekty.** W `JSON.ino` jest ok. 20 zmiennych globalnych z danymi pogody. Każda funkcja może je zmienić. To idealny moment na `struct` i klasy.
- **Nazwane stany zamiast „magicznych liczb".** `const int screens = 5; // number of screens - 1` i `case 0` … `case 5` łatwo pomylić. Lepsza jest tablica ekranów albo `enum class`.
- **Przycisk bez eliminacji drgań styków (debouncingu).** Drgania mogą czasem dać podwójne kliknięcie.
- **Testy i debugger.** Na razie debugujesz przez `Serial.println`. Naucz się breakpointów i testów jednostkowych.
- **Bazy danych, Linux, teoria sieci i algorytmy.** Tego jeszcze nie widać w Twoich projektach. Tego dotyczy ten plan.
- **Historia commitów.** Dużo „Update README.md" z edycji w przeglądarce. Lepiej commitować lokalnie i opisywać, co i dlaczego się zmieniło, np. „Add button debouncing".

### Ćwiczenie na start: zegar na klasach (C++)

Klas najlepiej uczyć się na kodzie, który dobrze znasz. Oto szkielet:

```cpp
// WeatherData.h – jedna struktura zamiast ~20 zmiennych globalnych
struct WeatherData {
  float temp = 0;
  float wind = 0;
  int code = 0;
  float hourlyTemp[6] = {};
  bool valid = false;
};

// Button.h – przycisk, który sam pilnuje drgań styków
class Button {
public:
  explicit Button(int pin, unsigned long debounceMs = 30);
  void begin();
  bool wasPressed();   // true tylko raz na jedno wciśnięcie
private:
  int pin_;
  unsigned long debounceMs_;
  bool stableState_ = false;
  bool lastReading_ = false;
  unsigned long lastChange_ = 0;
};

// Screen.h – każdy ekran sam wie, kiedy i jak się narysować
class Screen {
public:
  virtual ~Screen() = default;
  virtual bool needsRedraw() = 0;                    // czy coś się zmieniło?
  virtual void draw(Adafruit_SSD1306& display) = 0;  // narysuj ekran
};

class ClockScreen : public Screen {
public:
  bool needsRedraw() override;   // np. gdy zmieniła się sekunda
  void draw(Adafruit_SSD1306& display) override;
};
// ...tak samo TempScreen, WeatherScreen, RainScreen, SunScreen, ForecastScreen
```

Wtedy `loop()` robi się krótka:

```cpp
Button button(2);
ClockScreen clockScreen;
TempScreen tempScreen;
WeatherScreen weatherScreen;
// ...

Screen* screens[] = { &clockScreen, &tempScreen, &weatherScreen /* , ... */ };
const int SCREEN_COUNT = sizeof(screens) / sizeof(screens[0]);
int current = 0;

void loop() {
  if (button.wasPressed()) {
    current = (current + 1) % SCREEN_COUNT;
    screens[current]->draw(display);        // po zmianie ekranu rysuj od razu
  } else if (screens[current]->needsRedraw()) {
    screens[current]->draw(display);
  }
  maintainTime();
  maintainWeather();
}
```

Dodanie siódmego ekranu to teraz jedna nowa klasa i jeden wpis w tablicy. Nie musisz pilnować `screens = 5` ani numerów w `switch`.

Implementację `wasPressed()` napisz sam. Podpowiedź: zapamiętaj czas ostatniej zmiany odczytu i uznaj nowy stan za pewny dopiero wtedy, gdy utrzymuje się dłużej niż `debounceMs_`.

Dwie drobne poprawki w repo zegara:

- dodaj `.vscode/` do `.gitignore`, bo z tego folderu trafiły do repo pliki stanu debuggera,
- dodaj GitHub Action [`arduino/compile-sketches`](https://github.com/arduino/compile-sketches), która przy każdym pushu sprawdzi, czy kod się kompiluje. Pliku `secrets.h` nie ma w repo, więc dodaj `secrets.example.h` i w akcji skopiuj go jako `secrets.h`.

---

## 3. Jaki język wybrać

| Język | Do czego | Kiedy |
|---|---|---|
| **Python** | główny język: skrypty, automatyzacja, bazy danych, backend, analiza danych | od teraz |
| **SQL** | zapytania do baz danych | etap 2 |
| **Bash** | krótkie skrypty na serwer: kopie zapasowe, monitoring | z BASHED albo w etapie 3 |
| **C++** | Arduino i ESP32. Już go znasz, dokładasz klasy | cały rok, po trochu |
| **Swift** | aplikacje na iPhone'a i Maca w Xcode | etap 4 |

### Dlaczego Swift jako język „jak C++"

- Ma składnię z rodziny C: klamry, `if`, `for`, `switch`, `struct`, `class`, `enum`. Kod z Arduino przetłumaczysz bez trudu.
- Masz Maca, iPhone'a i Xcode, więc efekt zobaczysz od razu na swoim telefonie.
- Nie służy tylko do aplikacji. Napiszesz w nim narzędzie do terminala, serwer (framework Vapor), a nawet program na mikrokontroler (Embedded Swift działa m.in. na ESP32-C6).
- Dobrze uczy programowania obiektowego (klasy, struktury, protokoły) i bezpiecznej pracy z brakiem wartości (typy opcjonalne).

### A inne języki?

- **C#** jest najbliżej C++ i jest bardzo uniwersalny (backend w ASP.NET, aplikacje na Windows). To dobry wybór, jeśli kiedyś zechcesz pracować jako backend developer w dużej firmie. Na teraz dublowałby to, co daje Ci Python.
- **Java i Kotlin** to głównie Android i duże systemy firmowe. Masz iPhone'a, więc mniej Ci się przydadzą.
- **Go** jest prosty i świetny do serwerów, ale nie ma klas w znanej Ci formie. Możesz do niego wrócić za rok.
- **Rust** jest świetny, ale na tym etapie za trudny. Na później.

**Zasada:** jeden nowy język naraz. Następny zaczynasz, gdy w obecnym napiszesz od zera coś działającego bez tutoriala.

### Ściąga: C++ z Arduino → Python

| C++ (Arduino) | Python |
|---|---|
| `int x = 5;` | `x = 5` |
| `if (a && b) { ... }` | `if a and b:` (blok wyznacza wcięcie) |
| `for (int i = 0; i < 6; i++)` | `for i in range(6):` |
| `float hourlyTemp[6];` | `hourly_temp = []` (lista, sama rośnie) |
| `switch (code) { case 0: ... }` | `match code:` i `case 0:` |
| `struct WeatherData { ... };` | `@dataclass` i `class WeatherData:` |
| `7 / 2` na liczbach całkowitych daje `3` | `7 // 2` daje `3` (`7 / 2` daje `3.5`) |
| `String twoDigits(int v)` | `f"{v:02d}"` |
| `Serial.println(x);` | `print(x)` |
| `#include <ArduinoJson.h>` | `import json` |
| `// komentarz` | `# komentarz` |

---

## 4. Plan na 12 miesięcy

### Przykładowy tydzień (ok. 4–5 h)

- dzień 1 (60–90 min): wykład albo rozdział kursu,
- dzień 2 (60 min): zadania z kursu,
- weekend (2 h): własny projekt.

Zasada 50/50: połowa czasu na kurs, połowa na budowanie własnych rzeczy. W tygodniu ze sprawdzianami zrób chociaż 2 × 30 minut, żeby nie wypaść z rytmu. W ferie i wakacje możesz przyspieszyć.

### Projekt roku: domowa stacja pomiarowa

```mermaid
flowchart LR
    A["Arduino / ESP32 + SHT40<br/>(C++)"] -->|"HTTP POST, JSON"| B["API w FastAPI<br/>(Python, Docker na OMV)"]
    B --> C[(PostgreSQL)]
    C --> D["Wykresy<br/>(Grafana albo własna strona)"]
    B -->|"HTTP GET, JSON"| E["Aplikacja na iPhone'a<br/>(SwiftUI)"]
```

Każdy etap dokłada jeden kawałek tego schematu.

### Etap 1: Python i programowanie obiektowe (ok. 12 tygodni, ~50 h)

**Cel:** piszesz w Pythonie programy, które robią coś przydatnego, i rozumiesz klasy.

Czego się uczysz:

- podstaw Pythona w porównaniu z C++: typy, listy, słowniki (`dict`), zbiory (`set`), krotki, pętle, funkcje, moduły,
- wyjątków (`try`/`except`), pracy z plikami, JSON i CSV,
- środowiska projektu: `uv` (albo `venv` i `pip`) i instalowania pakietów (np. `requests`),
- programowania obiektowego: klasa i obiekt, `__init__`, metody, atrybuty, `@property`, dziedziczenie, kompozycja, polimorfizm, `@dataclass`, metody specjalne (`__str__`, `__eq__`),
- testów w `pytest`, debuggera w PyCharmie, adnotacji typów (`def f(x: int) -> str:`), formatowania i lintera `ruff`.

Źródła:

- **Główny kurs: [CS50P](https://cs50.harvard.edu/python/)** (Harvard, za darmo, z darmowym certyfikatem). 10 wykładów z zadaniami. Wykład 5 dotyczy testów, a wykład 8 programowania obiektowego.
- [Automate the Boring Stuff with Python](https://automatetheboringstuff.com/): darmowa książka online z praktycznymi skryptami.
- [Oficjalny tutorial Pythona](https://docs.python.org/pl/3/tutorial/), częściowo po polsku.
- [Exercism, ścieżka Python](https://exercism.org/tracks/python): darmowe ćwiczenia z mentorami.

Projekty (wybierz 2–3):

1. **Pogoda w terminalu.** Przenieś logikę z `JSON.ino` do Pythona. Klasa `WeatherClient` pobiera dane z Open-Meteo, `@dataclass Weather` je przechowuje, a program wypisuje prognozę. Porównasz ArduinoJson z modułem `json`.
2. **Porządkowacz plików albo kopia zapasowa.** Skrypt, który sortuje pliki (np. zdjęcia według daty) albo kopiuje folder na serwer. Argumenty podajesz w terminalu (`argparse`).
3. **Magazyn części elektronicznych, wersja 1.** Klasy `Part` i `Inventory`: dodawanie, szukanie, lista braków. Dane w pliku JSON. W etapie 2 przeniesiesz je do bazy danych.
4. **Zegar na klasach** w C++ (ćwiczenie z rozdziału 2).

Pasujące YSWS: **TTY**, czyli aplikacja w terminalu, np. w bibliotece [Textual](https://textual.textualize.io/). Cała aplikacja w Textual składa się z klas, więc to świetny trening programowania obiektowego. Druga opcja to **BASHED** (skrypty w Bashu, do 28 lutego 2027).

Po tym etapie:

- [ ] piszesz od zera program w Pythonie na 150–300 linii bez tutoriala,
- [ ] wyjaśniasz, czym są klasa, obiekt, metoda i dziedziczenie oraz kiedy ich używać,
- [ ] dzielisz program na moduły i piszesz do niego testy,
- [ ] szukasz błędów debuggerem, a nie tylko przez `print`.

### Etap 2: Bazy danych i SQL (ok. 8–10 tygodni, ~40 h)

**Cel:** projektujesz bazę, piszesz zapytania i łączysz bazę z Pythonem.

Czego się uczysz:

- modelu relacyjnego: tabela, wiersz, kolumna, klucz główny i obcy, relacje 1:1, 1:N i N:M (tabela łącząca),
- SQL: `SELECT`, `WHERE`, `ORDER BY`, `LIMIT`, funkcje agregujące (`COUNT`, `AVG`, `MIN`, `MAX`, `SUM`), `GROUP BY` i `HAVING`, `JOIN` (`INNER`, `LEFT`), podzapytania, `INSERT`, `UPDATE`, `DELETE`, `CREATE TABLE`, ograniczenia (`NOT NULL`, `UNIQUE`, `CHECK`, `FOREIGN KEY`),
- projektowania: normalizacja (1NF–3NF), diagram ERD, sensowne nazwy,
- indeksów (po co i kiedy), transakcji i ACID, typów danych (zwłaszcza daty i czasu),
- łączenia Pythona z bazą: moduł `sqlite3`, zapytania z parametrami (ochrona przed SQL injection), potem ORM (SQLAlchemy albo SQLModel),
- narzędzi: [DB Browser for SQLite](https://sqlitebrowser.org/) i DataGrip (masz go w licencji JetBrains).

Źródła:

- **Główny kurs: [CS50 SQL](https://cs50.harvard.edu/sql/)**: SQLite, projektowanie baz, optymalizacja, a na końcu PostgreSQL i MySQL.
- Szybki start: [SQLBolt](https://sqlbolt.com/), interaktywne lekcje w przeglądarce.
- Dla zabawy: [SQL Murder Mystery](https://mystery.knightlab.com/), w którym rozwiązujesz zagadkę kryminalną zapytaniami SQL. Do tego [Select Star SQL](https://selectstarsql.com/).
- Po polsku: zadania SQL z egzaminu INF.03 (rozdział 6) i e-materiały na [ZPE](https://zpe.gov.pl/) (wyszukaj „bazy danych").

Projekty:

1. **Magazyn części, wersja 2** w SQLite: tabele `parts`, `categories`, `locations`, `projects` i `project_parts` (relacja N:M). Zapytanie, które naprawdę Ci się przyda: „których części brakuje do projektu X?".
2. **Logger pogody.** Skrypt co 15 minut zapisuje dane z Open-Meteo do bazy. Zapytania: średnia temperatura dnia, najzimniejsza noc w miesiącu, porównanie z Twoim czujnikiem SHT40.
3. **Twoje dane.** Np. aktywności ze Stravy albo historia słuchanej muzyki w bazie i statystyki: kilometry w miesiącu, najczęściej słuchani wykonawcy.

Pasujące YSWS: **Disposition** (dowolny projekt, za muzyczny jest bonus, w nagrodę m.in. płyty i słuchawki) albo **Survive** (projekt działający offline, np. narzędzie do geocachingu z własną bazą).

Po tym etapie:

- [ ] projektujesz bazę z 4–6 tabelami i relacjami i rysujesz jej diagram,
- [ ] bez podpowiedzi piszesz zapytanie z `JOIN` i `GROUP BY`,
- [ ] wyjaśniasz, czym jest SQL injection i jak się przed nim bronić,
- [ ] dodajesz indeks i sprawdzasz (`EXPLAIN QUERY PLAN`), czy zapytanie przyspieszyło.

### Etap 3: Linux, sieci, Docker i backend (ok. 16 tygodni, ~70 h, część w wakacje)

**Cel:** Twoja stacja pomiarowa działa na serwerze i ma własne API.

**3a. Linux i terminal** (OMV działa na Debianie)

- poruszanie się po systemie, uprawnienia (`chmod`, `chown`), użytkownicy i grupy, procesy (`ps`, `htop`, `kill`), usługi `systemd` i logi (`journalctl`), `cron` albo timery systemd, `apt`,
- SSH z kluczami zamiast hasła, plik `~/.ssh/config`, `scp` i `rsync`,
- skrypty w Bashu: zmienne, warunki, pętle, kody wyjścia, `set -euo pipefail`.
- Źródła: [The Missing Semester](https://missing.csail.mit.edu/) (MIT), gra [OverTheWire: Bandit](https://overthewire.org/wargames/bandit/) i darmowa książka [The Linux Command Line](https://linuxcommand.org/tlcl.php).

**3b. Sieci (minimum dla backendowca)**

- adres IP, maska, brama, DHCP, DNS, NAT, porty, TCP i UDP, HTTP i HTTPS (TLS, certyfikaty),
- NTP znasz już z zegara. Teraz zobacz, co dzieje się pod spodem.
- Źródła: kurs Networking Basics w [Cisco Networking Academy](https://www.netacad.com/) (za darmo) i [dokumentacja HTTP w MDN](https://developer.mozilla.org/en-US/docs/Web/HTTP).
- Więcej teorii i ćwiczeń: [rozdział o sieciach w INFORMATYKA_W_PRAKTYCE.md](INFORMATYKA_W_PRAKTYCE.md#4-sieci-komputerowe).

**3c. Docker na serwerze OMV**

- obraz i kontener, `docker compose`, wolumeny (żeby dane przetrwały restart), sieci, zmienne środowiskowe i pliki `.env`,
- w OMV: wtyczka Compose z [omv-extras](https://wiki.omv-extras.org/),
- do nauki postaw: PostgreSQL z Adminerem, Uptime Kuma (monitoring usług) i Grafanę (wykresy),
- bezpieczeństwo: nie wystawiaj portów do internetu. Z zewnątrz łącz się przez VPN, np. [Tailscale](https://tailscale.com/). Rób kopie zapasowe według zasady 3-2-1 i sprawdź, czy da się z nich odtworzyć dane.
- Źródło: [Docker: Get started](https://docs.docker.com/get-started/).

**3d. Backend w Pythonie**

- HTTP od środka: metody (GET, POST, PUT, DELETE), kody odpowiedzi (200, 201, 400, 404, 500), nagłówki, JSON,
- REST API w **FastAPI**: ścieżki, walidacja danych (Pydantic), automatyczna dokumentacja pod `/docs`, połączenie z PostgreSQL (SQLModel albo SQLAlchemy), migracje bazy (Alembic), prosty klucz API, testy endpointów, logi,
- konfiguracja przez zmienne środowiskowe. Żadnych haseł w kodzie.
- Źródła: [tutorial FastAPI](https://fastapi.tiangolo.com/tutorial/), [SQLModel](https://sqlmodel.tiangolo.com/) i mapa umiejętności [roadmap.sh/backend](https://roadmap.sh/backend).

**Projekt etapu: stacja pomiarowa** (schemat wyżej)

1. Arduino albo ESP32 co minutę wysyła `POST /measurements` z temperaturą i wilgotnością. Zapytania HTTP umiesz już wysyłać z zegara.
2. FastAPI zapisuje pomiary w PostgreSQL, a `GET /measurements?from=...&to=...` je zwraca.
3. Grafana albo prosta strona HTML rysuje wykresy.
4. Całość uruchamia jeden plik `docker-compose.yml` na serwerze. Do tego README ze schematem.
5. Bonus: powiadomienie na telefon (np. [ntfy](https://ntfy.sh/)), gdy temperatura spadnie poniżej progu.
6. Bonus dla mechatronika: zamiast HTTP spróbuj MQTT (broker Mosquitto). To standard w IoT i w automatyce.

Jeśli serwer nie działa całą dobę, niech mikrokontroler zapamiętuje pomiary i wysyła je później.

Pasujące YSWS: sprawdź w czerwcu kanał #ysws. Latem Hack Club zwykle uruchamia większy program.

Po tym etapie:

- [ ] logujesz się na serwer kluczem SSH, czytasz logi usługi i ją restartujesz,
- [ ] piszesz `docker-compose.yml` dla aplikacji z bazą danych,
- [ ] piszesz API z 3–5 endpointami, walidacją i testami,
- [ ] umiesz opowiedzieć, co się dzieje od wpisania adresu w przeglądarce do wyświetlenia strony (DNS, TCP, TLS, HTTP).

### Etap 4: Swift i aplikacja na iPhone'a (ok. 14 tygodni, ~55 h)

**Cel:** aplikacja na Twój telefon, która pokazuje dane z Twojego API.

Czego się uczysz:

- Swifta: `let` i `var`, typy, typy opcjonalne (`?`, `if let`, `guard let`), `struct` kontra `class`, `enum` z wartościami powiązanymi, protokoły, domknięcia (closures), obsługa błędów, `async`/`await`,
- SwiftUI: widoki, stan (`@State`, `@Observable`), listy, nawigacja, formularze,
- sieci i danych: `URLSession` i `Codable` (dekodowanie JSON, porównaj z ArduinoJson), Swift Charts (wykresy), SwiftData (lokalna baza w aplikacji),
- uruchamiania na własnym iPhonie. Do testów wystarczy darmowe konto Apple: aplikacja działa 7 dni, potem wgrywasz ją ponownie. Płatne konto jest potrzebne dopiero do publikacji w App Store.

Źródła:

- [Develop in Swift Tutorials](https://developer.apple.com/tutorials/develop-in-swift) i [SwiftUI Tutorials](https://developer.apple.com/tutorials/swiftui) od Apple,
- [100 Days of SwiftUI](https://www.hackingwithswift.com/100/swiftui): darmowy kurs krok po kroku,
- [Stanford CS193p](https://cs193p.stanford.edu/): darmowe wykłady uniwersyteckie, gdy zechcesz wejść głębiej.

Projekt: **„Moja stacja"**. Lista ostatnich pomiarów, wykres z 24 godzin i ekran ustawień z adresem serwera. Bonus: widżet na ekran główny (WidgetKit). Spoza domu łączysz się z serwerem przez Tailscale z etapu 3.

Cel dodatkowy: **[Swift Student Challenge](https://developer.apple.com/swift-student-challenge/)**, konkurs Apple dla uczniów. Edycja 2027 przyjmuje zgłoszenia od 8 do 28 lutego 2027 i po raz pierwszy można zgłosić aplikację na dowolną platformę Apple. Aplikacja musi działać offline i dać się poznać w 3 minuty. Realny cel to edycja 2028, po etapie 4. Minimalny wiek zależy od kraju, więc sprawdź go w regulaminie.

Po tym etapie:

- [ ] budujesz aplikację SwiftUI z kilkoma ekranami i uruchamiasz ją na iPhonie,
- [ ] pobierasz JSON z API i pokazujesz go na liście i na wykresie,
- [ ] wyjaśniasz różnicę między `struct` a `class` w Swifcie.

### Przez cały rok, po trochu (ok. 1 h tygodniowo albo co drugi weekend)

- **C++ na Arduino i ESP32:** klasy (zegar), pliki `.h` i `.cpp` zamiast samych `.ino`, `enum class`, referencje i wskaźniki, `const` i `constexpr`, stos i sterta (i dlaczego `String` na małych mikrokontrolerach bywa problemem), maszyny stanów. Narzędzie: PlatformIO w VS Code albo w CLion. Źródło: [learncpp.com](https://www.learncpp.com/).
- **Git na wyższym poziomie:** opisowe commity, osobna gałąź na każdą funkcję, Issues jako lista zadań, tagi i Releases, GitHub Actions, rozwiązywanie konfliktów, `git rebase`. Źródło: [Pro Git po polsku](https://git-scm.com/book/pl/v2).
- **Algorytmy i struktury danych:** złożoność (notacja O), wyszukiwanie binarne, sortowanie, stos, kolejka, słownik (tablica haszująca), rekurencja, grafy (BFS). Jedno–dwa zadania tygodniowo na [Szkopule](https://szkopul.edu.pl/) albo z [Advent of Code](https://adventofcode.com/). Książka: „Algorytmy. Ilustrowany przewodnik" (Aditya Bhargava).
- **Dla zabawy i zrozumienia komputera od podstaw:** [Nand2Tetris](https://www.nand2tetris.org/). Budujesz komputer od bramek logicznych aż po system i grę, co dla mechatronika jest idealne. Do tego filmy Bena Eatera (YouTube) o komputerze 8-bitowym na płytkach stykowych.

### Po roku: co dalej

- [CS50x](https://cs50.harvard.edu/x/): pełne fundamenty informatyki, czyli C, pamięć i struktury danych. Spodoba Ci się, bo C wygląda jak C++.
- Sieci głębiej (Cisco NetAcad) i bezpieczeństwo: [OWASP Top 10](https://owasp.org/www-project-top-ten/) i zawody CTF dla uczniów [picoCTF](https://picoctf.org/).
- Automatyka i IT razem: Modbus, OPC UA, mini-SCADA (rozdział 6).
- Drugi język backendowy, jeśli zechcesz: C# (ASP.NET Core) albo Go.
- Pierwszy Pull Request do cudzego projektu open source (szukaj etykiety „good first issue").

---

## 5. Mapa umiejętności

Odhaczaj, co już umiesz. Pozycje oznaczone „(później)" nie są na ten rok.

### Python

- [ ] typy wbudowane, listy, słowniki, zbiory, list comprehension
- [ ] funkcje, argumenty domyślne i nazwane, moduły i pakiety
- [ ] wyjątki, pliki, JSON i CSV
- [ ] środowiska wirtualne i zależności (`uv`, `pyproject.toml`)
- [ ] biblioteka standardowa: `pathlib`, `datetime`, `argparse`, `logging`
- [ ] (później) generatory, dekoratory, `async`/`await`, sprawdzanie typów (mypy albo pyright)

### Programowanie obiektowe

- [ ] klasa, obiekt, konstruktor, metody, atrybuty
- [ ] enkapsulacja (co jest publiczne, a co nie) i `@property`
- [ ] dziedziczenie kontra kompozycja (i dlaczego częściej wybiera się kompozycję)
- [ ] polimorfizm i interfejsy: `abc` lub `Protocol` w Pythonie, `virtual` w C++, protokoły w Swifcie
- [ ] `dataclass` i `enum`
- [ ] (później) zasady SOLID, wzorce projektowe (strategia, obserwator, fabryka), wstrzykiwanie zależności

### Algorytmy i struktury danych

- [ ] złożoność czasowa: O(1), O(log n), O(n), O(n²)
- [ ] wyszukiwanie liniowe i binarne, sortowanie (i dlaczego w praktyce używasz `sorted`)
- [ ] stos, kolejka, tablica haszująca (słownik), drzewo, graf
- [ ] rekurencja
- [ ] (później) BFS i DFS, programowanie dynamiczne, algorytm Dijkstry

### Bazy danych

- [ ] model relacyjny, klucze, relacje 1:N i N:M
- [ ] `SELECT` z `WHERE`, `ORDER BY`, `GROUP BY`, `HAVING` i `JOIN`
- [ ] `INSERT`, `UPDATE`, `DELETE` i transakcje
- [ ] normalizacja do 3NF i diagram ERD
- [ ] indeksy i `EXPLAIN`
- [ ] SQLite i PostgreSQL, połączenie z Pythonem, ORM
- [ ] kopia zapasowa bazy (`pg_dump`) i jej odtwarzanie
- [ ] (później) funkcje okna, CTE, widoki, bazy NoSQL (np. Redis, MongoDB) i bazy szeregów czasowych (np. TimescaleDB, InfluxDB). Chodzi o to, żebyś wiedział, kiedy która się przydaje

### Git i GitHub

- [ ] commit z dobrym opisem, gałęzie, merge, rozwiązywanie konfliktów
- [ ] Pull Request z opisem i przegląd kodu (choćby własnego)
- [ ] Issues, Projects, Releases i tagi
- [ ] GitHub Actions: testy albo kompilacja przy każdym pushu
- [ ] `.gitignore`, sekrety poza repo, klucze SSH, podpisywanie commitów (klucz PGP już masz)

### Linux i serwer

- [ ] terminal: pliki, uprawnienia, procesy, potoki (`|`), `grep`, przekierowania
- [ ] SSH z kluczami, `rsync`
- [ ] usługi `systemd`, logi, `cron` albo timery
- [ ] skrypty w Bashu
- [ ] Docker i Docker Compose
- [ ] monitoring i kopie zapasowe według zasady 3-2-1

### Sieci

- [ ] adres IP, maska, brama, DHCP, DNS, NAT
- [ ] porty, TCP i UDP
- [ ] HTTP (metody, kody, nagłówki), HTTPS i certyfikaty
- [ ] MQTT (ważny w IoT i w automatyce)
- [ ] VPN (np. Tailscale albo WireGuard) zamiast otwierania portów

### Backend i API

- [ ] projektowanie REST API: zasoby, metody, kody odpowiedzi
- [ ] walidacja danych wejściowych
- [ ] uwierzytelnianie: klucz API, później tokeny; hasła przechowywane wyłącznie jako hash
- [ ] testy endpointów, logi, konfiguracja przez zmienne środowiskowe
- [ ] wdrożenie w kontenerze

### Bezpieczeństwo

- [ ] żadnych haseł ani kluczy w repozytorium. Jeśli już tam trafiły, zmień je, bo zostają w historii gita
- [ ] menedżer haseł i weryfikacja dwuetapowa (2FA) na GitHubie
- [ ] aktualizacje systemu i kontenerów
- [ ] zasada najmniejszych uprawnień
- [ ] SQL injection i XSS: czym są i jak się przed nimi bronić (OWASP Top 10)

### Jakość kodu

- [ ] debugger: breakpointy i podgląd zmiennych
- [ ] testy jednostkowe (`pytest`)
- [ ] formatowanie i linter (`ruff`), czytelne nazwy, krótkie funkcje
- [ ] README, dzięki któremu ktoś uruchomi projekt w 10 minut (to już umiesz)

### C++ i systemy wbudowane

- [ ] klasy, konstruktory, `virtual`, pliki `.h` i `.cpp`
- [ ] `enum class`, `struct`, `const`, `constexpr`
- [ ] referencje i wskaźniki, stos i sterta
- [ ] maszyna stanów, debouncing, przerwania
- [ ] PlatformIO i debugowanie sprzętowe (SWD/JTAG)
- [ ] (później) FreeRTOS na ESP32 (zadania, kolejki), MQTT na ESP32, aktualizacje przez sieć (OTA)

### Swift i iOS (etap 4)

- [ ] składnia Swifta, typy opcjonalne, `struct`, `class`, `enum` i protokoły
- [ ] SwiftUI: widoki, stan, nawigacja
- [ ] sieć (`URLSession`, `Codable`), Swift Charts, SwiftData
- [ ] uruchamianie na iPhonie i debugowanie w Xcode

---

## 6. Czego uczą w technikum

### Technik mechatronik (Twój zawód, symbol 311410)

Nauka trwa 5 lat i obejmuje dwie kwalifikacje:

- **ELM.03: Montaż, uruchamianie i konserwacja urządzeń i systemów mechatronicznych.** Egzamin zwykle w 3 klasie.
- **ELM.06: Eksploatacja i programowanie urządzeń i systemów mechatronicznych.** Egzamin zwykle w 5 klasie.

Po zdaniu obu egzaminów i ukończeniu szkoły dostajesz dyplom technika mechatronika.

Co jest w programie (dokładny rozkład na klasy ustala szkoła):

- BHP i podstawy mechatroniki,
- rysunek techniczny i dokumentacja techniczna, w tym CAD (Ty już projektujesz w Fusion),
- elektrotechnika, elektronika i pomiary,
- mechanika, materiały i części maszyn,
- pneumatyka, elektropneumatyka i hydraulika,
- czujniki, napędy i silniki elektryczne,
- montaż, uruchamianie, diagnostyka i konserwacja urządzeń,
- **programowanie sterowników PLC** w językach z normy IEC 61131-3. Są wśród nich języki graficzne (LD, czyli schemat drabinkowy; FBD, czyli bloki funkcyjne; SFC, czyli sekwencje kroków) i tekstowy ST (Structured Text, podobny do Pascala). W ELM.06 dochodzi też testowanie i modyfikowanie programów dla robotów przemysłowych,
- język obcy zawodowy, kompetencje personalne i społeczne, organizacja pracy małych zespołów,
- praktyki zawodowe w firmie.

Przykładowy przebieg nauki. Wynika z kolejności kwalifikacji, a Twoja szkoła może rozłożyć przedmioty inaczej:

| Klasa | Przedmioty zawodowe (przykład) |
|---|---|
| 1 | BHP, podstawy mechatroniki, rysunek techniczny, podstawy elektrotechniki |
| 2 | elektronika, materiały i części maszyn, pneumatyka i hydraulika, pracownia montażu |
| 3 | montaż i uruchamianie urządzeń, pomiary i diagnostyka; egzamin ELM.03 |
| 4 | eksploatacja urządzeń, sterowniki PLC, praktyki zawodowe |
| 5 | programowanie PLC i robotów, dokumentacja techniczna; egzamin ELM.06 i matura |

Do tego dochodzą przedmioty ogólne do matury, w tym informatyka w zakresie podstawowym (zwykle ok. 1 h tygodniowo w pierwszych klasach): algorytmy, programowanie w wybranym języku, arkusz kalkulacyjny, bezpieczeństwo w sieci.

Oryginalne dokumenty:

- [podstawa programowa: technik mechatronik](https://infozawodowe.men.gov.pl/image/professionCoreCurriculum/technik-mechatronik_fecb1ead49ed64a5c9b8ba39899b3d71.pdf) (MEN),
- [informator o egzaminie: technik mechatronik, 2024](https://www.oke.waw.pl/wp-content/uploads/OKE_WARSZAWA/EE/EE_Zawodowy/Informatory/2024/Technik_mechatronik.pdf) (OKE Warszawa), z przykładowymi zadaniami,
- dokładny plan Twojej szkoły (rozkład przedmiotów na klasy 1–5) dostaniesz u wychowawcy albo w sekretariacie.

### Dla porównania: technik informatyk i technik programista

Bardziej ciągnie Cię informatyka, więc zobacz, czego uczą się te klasy. Ich egzaminy to dobra lista kontrolna umiejętności.

- **Technik informatyk (351203)**
  - **INF.02: Administracja i eksploatacja systemów komputerowych, urządzeń peryferyjnych i lokalnych sieci komputerowych.** Budowa komputera, Windows i Linux, sieci lokalne (adresacja IP, przełączniki, routing), usługi sieciowe, bezpieczeństwo.
  - **INF.03** (opis niżej).
- **Technik programista (351406)**
  - **INF.03: Tworzenie i administrowanie stronami i aplikacjami internetowymi oraz bazami danych.** HTML i CSS, JavaScript, PHP, bazy danych i SQL (MySQL lub MariaDB), projektowanie i administrowanie bazą.
  - **INF.04: Projektowanie, programowanie i testowanie aplikacji.** Algorytmy, programowanie obiektowe, aplikacje konsolowe, okienkowe, mobilne i webowe, testowanie, dokumentacja. Programuje się w wybranym języku (np. C++, C#, Java, Python).

Jak to się ma do Twojego planu:

- Etapy 1–3 pokrywają dużą część INF.03 (bazy danych, SQL, backend) i INF.04 (programowanie obiektowe, testy). Brakuje głównie frontendu (HTML, CSS, JavaScript) i PHP, a JavaScript już trochę znasz.
- Linux i sieci z etapu 3 to kawałek INF.02. Sieci, serwery, dyski i szyfrowanie opisuje dokładniej [INFORMATYKA_W_PRAKTYCE.md](INFORMATYKA_W_PRAKTYCE.md).
- Rozkład przedmiotów tych klas i plan, jak przerobić je samemu, jest w [PLAN_PROGRAMISTA_INFORMATYK.md](PLAN_PROGRAMISTA_INFORMATYK.md).
- Darmowe ćwiczenia „jak na egzaminie" znajdziesz w [informatorze OKE dla technika programisty](https://www.oke.waw.pl/wp-content/uploads/OKE_WARSZAWA/EE/EE_Zawodowy/Informatory/2024/technik_programista.pdf). Są tam przykładowe zadania, zwłaszcza z SQL (INF.03) i z klas (INF.04). Oficjalna [podstawa programowa technika programisty](https://infozawodowe.men.gov.pl/image/professionCoreCurriculum/technik-programista_af1ea003d605edef1102875ad6c41b7f.pdf) zawiera pełną listę wymagań.
- Jeśli kiedyś zechcesz mieć „papier" z IT: kwalifikacyjne kursy zawodowe (KKZ) z INF.03 i INF.04 są dla osób dorosłych, a w szkołach publicznych zwykle są bezpłatne.
- Jeśli myślisz o studiach informatycznych, rozważ maturę rozszerzoną z informatyki (można ją pisać m.in. w Pythonie i C++). Ten plan dobrze do niej przygotowuje, a zadania algorytmiczne dorobisz na Szkopule.

### Mechatronika + informatyka = Twoja przewaga

Firmy i fabryki szukają ludzi, którzy rozumieją jednocześnie maszyny i dane (Przemysł 4.0, IIoT). Szkoła da Ci maszyny i sterowniki PLC, a ten plan da Ci dane, bazy i serwery. Możesz to połączyć:

- [OpenPLC](https://autonomylogic.com/) to otwarte oprogramowanie PLC. Program napiszesz w LD albo ST, a uruchomisz go np. na Raspberry Pi.
- Dane ze sterownika odczytasz przez Modbus TCP w Pythonie ([pymodbus](https://pymodbus.readthedocs.io/)), zapiszesz w PostgreSQL i pokażesz na wykresie w Grafanie. To mini-SCADA, czyli dokładnie to, co robi się w zakładach.
- Później poznaj OPC UA, standard komunikacji w automatyce (w Pythonie biblioteka [asyncua](https://github.com/FreeOpcUa/opcua-asyncio)).
- Zawody na tym styku: programista PLC i robotów, automatyk, programista systemów SCADA i MES, programista systemów wbudowanych.

---

## 7. Hack Club i YSWS

**Stan na 11 grudnia 2026.** YSWS (You Ship, We Ship) działa tak: budujesz projekt open source, Hackatime liczy Twój czas pracy, a Hack Club wysyła Ci nagrodę. Programy są dla nastolatków (do 18 lat) i zmieniają się co kilka tygodni, więc traktuj tę listę jako punkt startu.

### Pasujące do Ciebie

| Program | Co budujesz → co dostajesz | Do kiedy | Dla Ciebie |
|---|---|---|---|
| [BASHED](https://bashed.hackclub.com) | skrypty w Bash, Fish albo PowerShell i wyzwania → sklep z nagrodami (m.in. ziny, egzamin certyfikujący z administracji Linuksa, kamerki, laptop Framework 12) | 28 lutego 2027 | ★★★ skrypty do serwera: kopie zapasowe, monitoring |
| [TTY](https://tty.hackclub.com) | aplikacja w terminalu (TUI) → m.in. USB Rubber Ducky, Aseprite, subskrypcja Kagi | trwa, sprawdź datę końca | ★★★ etap 1: TUI w Pythonie (Textual) |
| [Disposition](https://disposition.hackclub.com) | dowolny projekt (za muzyczny jest bonus, od 10 grudnia także sprzętowy) → płyty winylowe, CD, kasety, słuchawki, odtwarzacze | trwa, sprawdź datę końca | ★★ statystyki muzyki w bazie danych |
| [Survive](https://survive.hackclub.com) | projekt działający offline albo „outdoorowy" → sprzęt turystyczny i granty na wędrówki | trwa, sprawdź datę końca | ★★ np. narzędzie do geocachingu działające offline |
| Hideout (kanał #hideout) | tydzień budujesz, tydzień szukasz błędów w cudzych projektach → punkty wymieniane m.in. na drukarkę 3D i laptopy | sezon 1 (4 rundy) od 25 listopada | ★★ nauka testowania i bezpieczeństwa |
| [Slop](https://slop.hackclub.com) | 4 h pracy nad dowolnym projektem w Hackatime → 20 $ na Claude albo inne narzędzie AI | trwa | ★ łatwa nagroda na start |
| [Shipmas](https://shipmas.hackclub.com) | projekt na co najmniej 15 h, AI maksymalnie 20% → m.in. drukarki 3D, Flipper Zero, iPad | 20 grudnia 2026 | przy Twoim tempie raczej za mało czasu |

Krótkie, na jeden weekend: **Choco** (strona o czekoladzie, 5 h pracy, w nagrodę tabliczka Tony's Chocolonely) i **Tickets** (projekt o ulubionym filmie, w nagrodę bilety do kina).

### Wyjazdy w Europie (ambitne)

- **[Crossroads](https://crossroads.hackclub.com)**: 30 osób, które zbudują projekty za ok. 65 h, pojedzie w lutym 2027 w podróż pociągiem przez Europę. Pozostali wymieniają godziny na nagrody w sklepie.
- **[Molten](https://molten.hackclub.com)**: hackathon w Islandii (Reykjavík), ok. lutego 2027. Godziny kodowania dają bilet. Zapisy (RSVP) trwają.
- **[Fjording](https://fjording.hackclub.com)**: tydzień w Bergen (Norwegia) w kwietniu 2027, 40 miejsc. Trzeba nabić 100 h.

Przy 3–6 h tygodniowo to ambitne progi. Poza tym wyjazd za granicę przed 18. rokiem życia wymaga zgody rodziców, więc sprawdźcie razem warunki: koszty, opiekę i ubezpieczenie.

**Raczej nie dla Ciebie:** programy o grach (Cupid, Castoff, Shredder, Taiyaki, Player Two, Soap) i wydarzenia tylko w USA (Uplink, Cocoa). Program Domo (integracje z Home Assistant) pasowałby do Ciebie, ale organizator go wstrzymał. Obserwuj kanał #domo.

### Jak zacząć

1. Zainstaluj [Hackatime](https://hackatime.hackclub.com/). Liczy czas programowania i wymaga go większość YSWS. Działa m.in. z VS Code i z IDE od JetBrains, instrukcja jest na stronie, a pomoc na kanale #hackatime-help.
2. Projekty do YSWS zwykle muszą być publiczne (open source), więc pilnuj, żeby w repo nie było haseł ani kluczy.
3. Bierz jeden YSWS na etap, dopasowany do tego, czego się akurat uczysz. Nie łap wszystkich naraz.
4. Zasady dotyczące AI są różne. Np. w Shipmas kod z AI może stanowić najwyżej 20% projektu. Twoje podejście z README zegara („AI jako pomocnik") dobrze do tego pasuje.
5. Kanały na Slacku: #ysws (nowe programy), #ysws-bulletin (przeglądy), #happenings (cotygodniowy newsletter), #ship (pokazujesz skończony projekt), #poland i #polska-hackclub (polscy uczestnicy).

---

## 8. Twój sprzęt i konta

### Mac mini

- [Homebrew](https://brew.sh/): instalowanie programów z terminala.
- Python przez [uv](https://docs.astral.sh/uv/): jedno narzędzie do wersji Pythona, środowisk i pakietów.
- Docker Desktop albo OrbStack: testujesz kontenery na Macu, zanim wrzucisz je na serwer.
- Edytory: PyCharm, DataGrip i CLion (JetBrains) albo VS Code, a w etapie 4 Xcode.

### JetBrains (licencja edukacyjna)

- **PyCharm** w wersji Pro: debugger, testy, narzędzia do baz danych, praca na serwerze przez SSH.
- **DataGrip**: wygodna praca z SQLite i PostgreSQL.
- **CLion** z PlatformIO: Arduino i ESP32 z podpowiedziami i prawdziwym debuggerem.
- Wtyczka **JetBrains Academy**: darmowe kursy wewnątrz IDE.

### GitHub Education

- GitHub Pro (np. GitHub Pages także z prywatnych repozytoriów), Codespaces i Copilot w planie dla uczniów.
- Oferty partnerów (domeny, kredyty w chmurze, kursy) często się zmieniają, więc sprawdzaj [aktualną listę](https://education.github.com/pack). Darmowa domena przyda się, gdy zechcesz pokazać projekt światu.

### Serwer OMV

- To Twoje laboratorium. Ucz się Linuksa przez SSH, a usługi stawiaj w Docker Compose.
- Cztery zasady:
  1. Nie otwieraj portów na routerze. Z zewnątrz łącz się tylko przez VPN (Tailscale).
  2. Rób kopie zapasowe według zasady 3-2-1 i sprawdzaj, czy da się z nich odtworzyć dane.
  3. Regularnie aktualizuj system i kontenery.
  4. Eksperymenty, które mogą coś zepsuć, rób w kontenerach, a nie bezpośrednio w systemie.
- Usługi warte postawienia dla nauki: PostgreSQL z Adminerem, Uptime Kuma, Grafana, własny serwer Git (Forgejo) i ntfy (powiadomienia na iPhone'a).

### iPhone i Xcode

- Swift Playgrounds na Macu to lekki start ze Swiftem, zanim otworzysz Xcode.
- Na swój iPhone wgrasz aplikację z darmowym kontem Apple (działa 7 dni). Płatne konto jest potrzebne tylko do App Store.

---

## 9. Jak się uczyć i jak używać AI

### Zasady

1. **Buduj więcej, niż oglądasz.** Po każdym wykładzie napisz coś swojego, choćby mały program.
2. **Zasada 20 minut.** Gdy utkniesz, szukaj sam przez 20 minut (dokumentacja, debugger, `print`). Dopiero potem pytaj.
3. **Notatki w repo.** Prywatne repo `nauka` z plikiem na każdy tydzień: czego się nauczyłeś i co było trudne. Raz w miesiącu je przeglądaj.
4. **Kończ projekty.** Mały, skończony projekt z README jest wart więcej niż trzy porzucone. Twój zegar to dobry wzór.
5. **Pokazuj, co robisz:** kanał #ship na Slacku, README, krótki film albo GIF.
6. **Czytaj cudzy kod:** biblioteki, których używasz (np. NTPClient), i projekty z #ship.
7. **Co 3 miesiące zrób przegląd.** Odhacz listy z rozdziału 5 i popraw plan.

### AI (Claude, Gemini, Copilot) jako korepetytor, nie autor

- Na etapie nauki wyłącz automatyczne podpowiedzi Copilota w edytorze albo włączaj je dopiero po napisaniu własnej wersji.
- Proś o wyjaśnienia, podpowiedzi i ocenę kodu, a nie o gotowe rozwiązanie. Przykładowe prośby:
  - „Nie pisz kodu. Zadaj mi 3 pytania, które naprowadzą mnie na rozwiązanie."
  - „Oto mój kod. Wskaż 3 największe problemy, ale nie poprawiaj ich za mnie."
  - „Wytłumacz mi ten fragment linijka po linijce, a potem daj mi podobne zadanie do samodzielnego rozwiązania."
  - „Przepytaj mnie z SQL: daj 5 zadań o rosnącej trudności i sprawdź moje odpowiedzi."
- Jeśli AI napisało fragment kodu, napisz go następnego dnia sam z pamięci. Jeśli się nie da, to jeszcze go nie rozumiesz.
- W YSWS często obowiązują limity użycia AI. Twoje podejście z README zegara jest dokładnie tym, czego oczekują.

---

## 10. Źródła

### Python i programowanie obiektowe

- [CS50P: Introduction to Programming with Python](https://cs50.harvard.edu/python/)
- [Automate the Boring Stuff with Python](https://automatetheboringstuff.com/)
- [Oficjalny tutorial Pythona (częściowo po polsku)](https://docs.python.org/pl/3/tutorial/)
- [Exercism: Python](https://exercism.org/tracks/python)
- [Real Python](https://realpython.com/) (artykuły, m.in. o programowaniu obiektowym)
- [Textual](https://textual.textualize.io/) (aplikacje w terminalu)
- Książka: „Python. Instrukcje dla programisty" (Eric Matthes, polskie wydanie „Python Crash Course")

### Bazy danych

- [CS50 SQL: Introduction to Databases with SQL](https://cs50.harvard.edu/sql/)
- [SQLBolt](https://sqlbolt.com/)
- [SQL Murder Mystery](https://mystery.knightlab.com/)
- [Select Star SQL](https://selectstarsql.com/)
- [PostgreSQL Exercises](https://pgexercises.com/)
- [Use The Index, Luke](https://use-the-index-luke.com/) (indeksy)
- [DB Browser for SQLite](https://sqlitebrowser.org/)
- (później) [CMU 15-445: Database Systems](https://15445.courses.cs.cmu.edu/) (wykłady na YouTube)

### Linux, sieci i serwer

- [The Missing Semester of Your CS Education](https://missing.csail.mit.edu/)
- [OverTheWire: Bandit](https://overthewire.org/wargames/bandit/)
- [The Linux Command Line (darmowa książka)](https://linuxcommand.org/tlcl.php)
- [Cisco Networking Academy](https://www.netacad.com/)
- [MDN: HTTP](https://developer.mozilla.org/en-US/docs/Web/HTTP)
- [Docker: Get started](https://docs.docker.com/get-started/)
- [omv-extras (wtyczki do OMV)](https://wiki.omv-extras.org/)
- [Tailscale](https://tailscale.com/)
- [ntfy](https://ntfy.sh/)

### Backend

- [FastAPI: tutorial](https://fastapi.tiangolo.com/tutorial/)
- [SQLModel](https://sqlmodel.tiangolo.com/)
- [roadmap.sh: Backend](https://roadmap.sh/backend)

### Swift i iOS

- [Develop in Swift Tutorials](https://developer.apple.com/tutorials/develop-in-swift)
- [SwiftUI Tutorials](https://developer.apple.com/tutorials/swiftui)
- [100 Days of SwiftUI](https://www.hackingwithswift.com/100/swiftui)
- [Stanford CS193p](https://cs193p.stanford.edu/)
- [Swift Student Challenge](https://developer.apple.com/swift-student-challenge/)

### C++ i systemy wbudowane

- [learncpp.com](https://www.learncpp.com/)
- [PlatformIO](https://platformio.org/)
- [arduino/compile-sketches (GitHub Action)](https://github.com/arduino/compile-sketches)

### Fundamenty informatyki i algorytmy

- [CS50x: Introduction to Computer Science](https://cs50.harvard.edu/x/)
- [Nand2Tetris](https://www.nand2tetris.org/)
- [Teach Yourself Computer Science](https://teachyourselfcs.com/) (lista najlepszych książek i kursów)
- [Szkopuł](https://szkopul.edu.pl/) (zadania algorytmiczne po polsku)
- [Advent of Code](https://adventofcode.com/) (nowe zadania w grudniu, archiwum zawsze dostępne)
- Książka: „Algorytmy. Ilustrowany przewodnik" (Aditya Bhargava)

### Git

- [Pro Git po polsku](https://git-scm.com/book/pl/v2)

### Bezpieczeństwo

- [OWASP Top 10](https://owasp.org/www-project-top-ten/)
- [picoCTF](https://picoctf.org/)

### Po polsku

- Pasja informatyki (YouTube): kursy od podstaw, m.in. C++ i bazy danych.
- Gynvael Coldwind (YouTube) i jego książka „Zrozumieć programowanie".
- [Zintegrowana Platforma Edukacyjna](https://zpe.gov.pl/): e-materiały do kształcenia zawodowego.

### Technikum i egzaminy

- [Podstawa programowa: technik mechatronik](https://infozawodowe.men.gov.pl/image/professionCoreCurriculum/technik-mechatronik_fecb1ead49ed64a5c9b8ba39899b3d71.pdf)
- [Podstawa programowa: technik programista](https://infozawodowe.men.gov.pl/image/professionCoreCurriculum/technik-programista_af1ea003d605edef1102875ad6c41b7f.pdf)
- [Informator OKE: technik mechatronik (2024)](https://www.oke.waw.pl/wp-content/uploads/OKE_WARSZAWA/EE/EE_Zawodowy/Informatory/2024/Technik_mechatronik.pdf)
- [Informator OKE: technik programista (2024)](https://www.oke.waw.pl/wp-content/uploads/OKE_WARSZAWA/EE/EE_Zawodowy/Informatory/2024/technik_programista.pdf)
- [Podstawa programowa informatyki w szkole ponadpodstawowej (ZPE)](https://zpe.gov.pl/podstawa-programowa/szkola-ponadpodstawowa/informatyka)

### Automatyka i IT

- [OpenPLC](https://autonomylogic.com/)
- [pymodbus](https://pymodbus.readthedocs.io/)
- [asyncua (OPC UA w Pythonie)](https://github.com/FreeOpcUa/opcua-asyncio)

### Hack Club

- [Hackatime](https://hackatime.hackclub.com/)
- Kanały na Slacku: #ysws, #ysws-bulletin, #happenings, #ship, #poland, #polska-hackclub

---

## 11. Pierwszy tydzień

- [ ] Zainstaluj Homebrew, `uv` oraz PyCharm (licencja JetBrains), a potem skonfiguruj Hackatime.
- [ ] Załóż prywatne repo `nauka`, wrzuć tam ten plik i notuj postępy (jeden plik na tydzień).
- [ ] Obejrzyj wykład 0 z CS50P i zrób zadania.
- [ ] Przepisz funkcję `isSummerTime()` z `clock.ino` na Pythona i napisz do niej testy w `pytest`. Uwaga: w C++ `/` na liczbach całkowitych obcina wynik, a w Pythonie trzeba do tego użyć `//`.

  ```python
  # test_czas.py
  from czas import is_summer_time   # Twoja funkcja: (rok, miesiąc, dzień, godzina UTC)

  def test_przed_zmiana_czasu_w_marcu():
      # 28 marca 2027 to ostatnia niedziela marca. Czas zmienia się o 1:00 UTC.
      assert is_summer_time(2027, 3, 28, 0) is False

  def test_po_zmianie_czasu_w_marcu():
      assert is_summer_time(2027, 3, 28, 1) is True

  def test_ostatnia_niedziela_pazdziernika():
      # 31 października 2027 to ostatnia niedziela października.
      assert is_summer_time(2027, 10, 31, 0) is True
      assert is_summer_time(2027, 10, 31, 1) is False
  ```

- [ ] Na Slacku dołącz do kanałów #ysws-bulletin, #happenings, #poland, #tty i #bashed.
- [ ] W repo zegara dodaj `.vscode/` do `.gitignore` i zacznij pisać klasę `Button`.

Powodzenia! Wróć do tego pliku za 3 miesiące, odhacz, co umiesz, i popraw plan pod siebie.
