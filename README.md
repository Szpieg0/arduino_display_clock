**🇬🇧English version of README is available [here](README-EN.md).**

# Arduino Display Clock

Projekt biurkowego zegara i wieloekranowego wyświetlacza danych (m.in pogodowych) zbudowany z Arduino Uno R4 WiFi, wyświetlacza OLED 128 × 64 px i czujnika Adafruit SHT40.
Powstał on, jako praktyczny projekt do pozyskania nowych umiejętności w zakresie programowania, obsługi Wi-Fi, biblioteki RTC, protokołu NTP, czujników oraz pobierania i przetwarzania danych JSON.

<img src="Images/next2.jpeg" alt="Zdjęcie projektu" width="300">
<img src="Images/gif.GIF" alt="Gif przedstawiający działanie gotowego projektu" width="300">

## Dokładny opis i założenia projektu

Urządzenie po uruchomieniu łączy się z siecią Wi-Fi, pobiera aktualny czas z serwera NTP i następnie utrzymuje aktualny zegar w oparciu o pobrany czas oraz czas liczony przez mikrokontroler w funkcji millis(). Synchronizacja czasu odbywa się co 30 minut, a w razie problemu połączenia kod ponawia próbę co 5 i pół sekundy.

Projekt zawiera również:
- odczyt temperatury i wilgotności z czujnika Adafruit SHT40 który jest podłączony do Arduino przez port QWIIC,
- aktualną temperaturę, prędkość wiatru i kod pogody WMO pobierane z API Open-Meteo co 15 minut,
- datę, rok i procent dni roku który już minął oraz dzień tygodnia, 
- informacje o opadach deszczu i śniegu oraz ciśnieniu atmosferycznym,
- godzinę wschodu i zachodu słońca dla podanej lokalizacji,
- wykres temperatury dla sześciu następnych godzin.

Przy zmianach połączenia, niepoprawnych danych lub niedostępności API ekran powinien wyświetlić komunikat „No data!”.

## Mój udział w tworzeniu projektu
Podczas przygotowywania projektu kierowałem się zasadą, że AI ma być używane jako mój pomocnik, a nie jako coś, co napisze cały kod za mnie.
Myślę, że udało mi się to osiągnąć, gdyż wszystkie pliki starałem się napisać samodzielnie a w nielicznych przypadkach posiłkowałem się pomocą od Claude w budowaniu skomplikownych funkcji takich jak parser JSON czy rozpoznanie czasu letniego lub zimowego.
Nawet jeśli niektórych elementów kodu nie pisałem sam to czytałem je uważnie i starałem się zrozumieć jak działają abym miał wiedzę jak działa mój własny projekt 😁
Również zaprzeczyć nie mogę że sporo rozmawiałem z Gemini i Claude na temat działania niektórych bibliotek aby też wiedzieć jak co działa na przyszłość. Łącznie przez wiele godzin tworzenia projektu przypomniałem sobie sporo wiedzy z zakresu C++ i Arduino, a także nauczyłem się wielu nowych rzeczy.

## Ekrany projektu
| Ekran | Zdjęcie |
| --- | --- |
| Godzina, minuta, sekunda oraz liczba sekund, które upłynęły od początku dnia. | <img src="Images/Screen1.jpeg" alt="Ekran zegara" width="300"> |
| Aktualna temperatura i wilgotność powietrza w procentach pobrana z czujnika Adafruit SHT40. | <img src="Images/Screen2.jpeg" alt="Ekran czujnika SHT40" width="300"> |
| Dzień tygodnia, dzień i miesiąc, rok, procent dni roku które minęły, prosty wykres pokazujący procent dni roku. | <img src="Images/Screen7.jpeg" alt="Ekran z datą, dniem tygodnia itp." width="300"> |
| Aktualna temperatura pobrana z API Open-Meteo dla podanej lokalizacji, kod pogody WMO oraz prędkość wiatru. | <img src="Images/Screen3.jpeg" alt="Ekran pogody" width="300"> |
| Statystyki dotyczące deszczu, opadów śniegu, ciśnienia itp. | <img src="Images/Screen4.jpeg" alt="Ekran opadów" width="300"> |
| Godzina wschodu i zachodu słońca dla podanej lokalizacji. | <img src="Images/Screen5.jpeg" alt="Ekran wschodu i zachodu słońca" width="300"> |
| Wykres prognozy temperatury dla następnych sześć godzin. | <img src="Images/Screen6.jpeg" alt="Ekran prognozy temperatury" width="300"> |

Każdy ekran ma własny układ graficzny i znajduje się we własnym pliku `.ino`. Przycisk podłączony do pinu 2 przełącza ekrany po każdym naciśnięciu.

## Spis części

| Część | Ilość | Cena |
| --- | ---: | ---: |
| Arduino Uno R4 WiFi | 1 | ~120zł|
| Przycisk | 1 | - |
| Płytka stykowa | 1 | - |
| Przewody i zworki | 1 zestaw | - |
| Rezystor do układu przycisku (np. 100 Ω) | 1 | - |
| Monochromatyczny wyświetlacz 1,1 inch OLED 128 × 64 px kompatybilny z Adafruit SSD1306 | 1 | ~20zł |
| Czujnik Adafruit SHT40 | 1 | ~35zł |
| Przewód QWIIC | 1 | ~12zł|
| Kabel USB-C | 1 | - |
| Wydrukowany w 3D model obudowy z miejscem na wyświetlacz | 1 | - |

## Wykorzystane biblioteki

- `RTC`
- `NTPClient`
- `WiFiS3` lub `WiFiC3` w zależności od płytki
- `WiFiUdp`
- `Wire`
- `Adafruit_GFX`
- `Adafruit_SSD1306`
- `Adafruit_SHT4x`
- `ArduinoJson`

## Schemat działania

1. Arduino uruchamia wyświetlacz i pokazuje komunikat `Connecting`.
2. Płytka łączy się z siecią Wi-Fi zdefiniowaną w pliku `secrets.h`.
3. Czas jest pobierany z serwera NTP i przeliczany na czas lokalny dla wybranej strefy czasowej.
4. Pętla `loop()` obsługuje przełączanie ekranów i aktualizuje dane.
5. Czujnik SHT40 jest odczytywany co sekundę, gdy jest dostępny.
6. Dane pogodowe z Open-Meteo są pobierane co 15 minut przez JSON bez klucza API.
7. Przycisk przełącza między siedmioma ekranami.

## Uruchomienie projektu

1. Pobierz i rozpakuj zawartość repozytorium, a następnie otwórz `arduino_display_clock.ino` w Arduino IDE.
2. Zainstaluj wszystkie biblioteki wymienione w sekcji „Wykorzystane biblioteki”.
3. Utwórz plik `secrets.h` obok plików `.ino` i wpisz:
   ```cpp
   #define WIFI_SSID "nazwa_sieci"
   #define WIFI_PASS "haslo_sieci"
   ```
   *Plik `secrets.h` jest dodany do `.gitignore`, dlatego nie powinien trafiać do publicznego repozytorium.*

4. Podłącz wyświetlacz OLED przez magistralę I2C zgodnie z oznaczeniami SDA i SCL.
5. Podłącz czujnik SHT40 przez port QWIIC.
6. Podłącz przycisk do pinu `2`. Przy obecnym układzie wejścia przycisku w kodzie użyty jest tryb `INPUT`. Więcej informacji o układzie z rezystorem zewnętrznym znajdziesz na stronie [The Robotics Backend - „Using an external resistor instead of Arduino INPUT_PULLUP”](https://roboticsbackend.com/arduino-input_pullup-pinmode/).
7. Ustaw adres swojego wyświetlacza w `SCREEN_ADDRESS`. Domyślnie jest to `0x3C`.
8. W razie potrzeby zmień serwer NTP w zmiennej `timeClient`. Domyślnie są ustawione 4 serwery powiązane z Polską.
9. W głównym pliku projektu na górze ustaw swoje współrzędne domowe czyli w linijkach `18` i `19` oraz w linijce `20` ustaw nazwę miasta.
10. Swoją strefę czasową możesz ustawić w linijce `77` głównego pliku. Domyślnie jest to 1 i jest ona automatycznie zmieniana w zależności od tego czy jest czas letni czy zimowy. Kod nie obsługuje czasu z połową godziny strefy czasowej lub kwadransem. W razie potrzeby istnieje możliwość zmiany funkcji `isSummerTime` w pliku `clock.ino` aby dopasować ją do własnej strefy czasowej.
11. Jeśli nie chcesz lub nie masz wejścia QWIIC to możesz w linijce `22` w głównym pliku zmienić Wire1 na Wire i podłączyć czujnik SHT40 przez magistralę I2C na płytce.

#### *Mam nadzieję, że podłączenie własnych podzespołów i uruchomienie programu nie sprawią problemów. Aby ułatwić i przyspieszyć konfigurację, przygotowałem zestaw dyrektyw #define. Wystarczy zmienić odpowiednie wartości, a program dostosuje się do użytych danych — bez konieczności wprowadzania zmian w wielu miejscach kodu.*

## Uwagi dotyczące uruchomienia projektu
- Kod używa `JsonDocument` z biblioteki `ArduinoJson` 7.x. Zainstaluj wersję 7.x; wersja Arduino IDE nie określa wersji biblioteki.
- Zachęcam do ustawienia serwera NTP który znajduje się najbliżej twojej lokalizacji, aby uzyskać dokładniejszy czas.
- Jeśli nie masz kabla QUWIIC to oczywiście możesz lekko zmienić kod i podłączyć czujnik SHT40 przez magistralę I2C.

## Pliki projektu z kodem

| Plik | Zadanie |
| --- | --- |
| `arduino_display_clock.ino` | Konfiguracja, setup, obsługa przycisku i główna pętla |
| `clock.ino` | Synchronizacja czasu i ekran zegara |
| `date.ino` | Kalendarz i dane dotyczące daty |
| `temperature.ino` | Ekran temperatury i wilgotności |
| `JSON.ino` | Pobieranie i parsowanie danych z Open-Meteo |
| `weather.ino` | Aktualna pogoda i opis kodu WMO |
| `rain.ino` | Opady, ciśnienie i UV |
| `sun.ino` | Wschód i zachód słońca |
| `forecast.ino` | Wykres prognozy temperatury |

## Niektóre problemy które napotkałem podczas tworzenia projektu
 - Problem z aktualizacją czasu przez serwery NTP. Gdy korzystałem z jednego serwera to po pierwszym podłączeniu płytki po dłuższym czasie zawsze wyświetlacz pokazywał błąd NTP, Dopiero po wielu zmianach, wydłużeniu czasu oczekiwania i dodaniu kilku serwerów NTP które są próbowane po kolei udało mi się rozwiązać ten problem,
 - Nie zajmowałem się wcześniej zbyt dużo parsowaniem JSON więc akurat w tym module mocno pomógł mi Claude a ja studiowałem jego kod i starałem się go zrozumieć. Było to szybsze zdecydowanie rozwiązanie niż samodzielne szukanie w dokumentacji i przykładach,
 - Gdy synchronizacja czasu nie zadziałała porawnie to moduł czasu liczył od piwrszego styczna 1970 roku,
 - Tekst w niektórych miejsach nie mieścił się w wyświetlaczu i trzeba było go skracać lub zmieniać układ graficzny,
 - Dodałem rezystor zewnętrzny do układu z przyciskiem i teraz działa on poprawnie,
 - W niektórych miejscach musiałem dodać zmienną bool needsReftesh aby ekran nie był przemęczonym ciągłym odświerzaniem,
 - zegar wewnętrzny RTC był bardzo niedokładny bo co minutę śpieszył się o jedną lub dwie sekundy więc przeszedłem na synchronizację czasu z NTP i liczenie w 100% później czasu z millis() więc aktualnie zegar jest bardzo dokładny i nie wymaga kalibracji.


 
## Model 3D
Dla swojego wyświetlacza OLED zaprojektowałem podstawkę w programie Fusion, która umożliwia montaż wyświetlacza w pozycji poziomej. Model jest dostępny w pliku STL `3D_model`.

Myślę, że większość wyświetlaczy OLED 128 × 64 px 1,1 Inchbędzie pasować do tego modelu. PDF zawierający wymiary podstawki znajduje się w repozytorium pod nazwą `Arduino Display Clock Drawing.pdf`
<img src="Images/next.jpeg" alt="Zdjęcie modelu 3D" width="300">
<img src="Images/left.jpeg" alt="Zdjęcie modelu 3D - ujęcie 2" width="300">

## Licencja
**MIT License** dostępna w pliku LICENSE.
## Dane
Weather data is provided by **Open-Meteo API**. For more information, visit [Open-Meteo](https://open-meteo.com/).

### Projekt również powstał w ramach programu Phantom na Hack Club. Więcej informacji o HC i Phantom'ie znajdziesz na stronie [Hack Club](https://hackclub.com).
<img src="https://assets.hackclub.com/flag-standalone.svg
" alt="Zdjęcie modelu 3D" width="500">