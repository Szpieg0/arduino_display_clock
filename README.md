# Arduino Display Clock

Projekt biurkowego zegara i wieloekranowego wyświetlacza danych pogodowych zbudowany z Arduino Uno R4 WiFi, wyświetlacza OLED 128 × 64 px i czujnika Adafruit SHT40.
Powstał jako praktyczny projekt do nauki Arduino, obsługi Wi-Fi, biblioteki RTC, protokołu NTP, czujników oraz pobierania i przetwarzania danych JSON.

![Zdjęcie projektu](Images/next2.jpeg)

## Dokładny opis i założenia projektu

Urządzenie po uruchomieniu łączy się z siecią Wi-Fi, pobiera aktualny czas z serwera NTP i następnie utrzymuje zegar w oparciu o RTC oraz czas liczony przez mikrokontroler. Synchronizacja czasu odbywa się co 30 minut, a w razie problemu połączenia kod ponawia próbę co 70 sekund.

Projekt zawiera również:
- odczyt temperatury i wilgotności z czujnika Adafruit SHT40,
- aktualną temperaturę, prędkość wiatru i kod pogody WMO pobierane z API Open-Meteo co 15 minut,
- informacje o opadach deszczu i śniegu oraz ciśnieniu,
- godzinę wschodu i zachodu słońca,
- wykres temperatury dla sześciu kolejnych godzin.

Przy zmianach połączenia, niepoprawnym danych lub niedostępności API ekran może wyświetlić komunikat „No data!”.


## Ekrany projektu

| Ekran | Zdjęcie |
| --- | --- |
| Godzina, minuta, sekunda oraz liczba sekund, które upłynęły od początku dnia. | ![Ekran zegara](Images/Screen1.jpeg) |
| Aktualna temperatura i wilgotność pobrana z czujnika Adafruit SHT40. | ![Ekran czujnika SHT40](Images/Screen2.jpeg) |
| Aktualna temperatura pobrana z API Open-Meteo dla podanej lokalizacji, kod pogody WMO oraz prędkość wiatru. | ![Ekran pogody](Images/Screen3.jpeg) |
| Statystyki dotyczące deszczu, opadów śniegu i ciśnienia. | ![Ekran opadów](Images/Screen4.jpeg) |
| Godzina wschodu i zachodu słońca dla podanej lokalizacji. | ![Ekran wschodu i zachodu słońca](Images/Screen5.jpeg) |
| Wykres prognozy temperatury na następne sześć godzin. | ![Ekran prognozy temperatury](Images/Screen6.jpeg) |

Każdy ekran ma własny układ graficzny i znajduje się we własnym pliku `.ino`. Przycisk podłączony do pinu 2 przełącza ekrany po każdym naciśnięciu.



## Spis części

- Arduino Uno R4 WiFi,
- przycisk,
- płytka stykowa,
- przewody i zworki,
- rezystor do układu przycisku,
- monochromatyczny wyświetlacz OLED 128 × 64 px kompatybilny z Adafruit SSD1306,
- czujnik Adafruit SHT40,
- przewód lub złącze QWIIC,
- kabel USB-C,
- wydrukowany w 3D model obudowy z miejscem na wyświetlacz.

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
3. Czas jest pobierany z serwera NTP i przeliczany na czas lokalny dla Polski.
4. Pętla `loop()` obsługuje przełączanie ekranów i aktualizuje dane.
5. Czujnik SHT40 jest odczytywany co sekundę.
6. Dane pogodowe z Open-Meteo są pobierane co 15 minut.
7. Przycisk przełącza między sześcioma ekranami.

## Uruchomienie projektu

1. Pobierz i rozpakuj zawartość repozytorium, a następnie otwórz `arduino_display_clock.ino` w Arduino IDE.
2. Zainstaluj wszystkie biblioteki wymienione w sekcji „Wykorzystane biblioteki”.
3. Utwórz plik `secrets.h` obok plików `.ino` i wpisz:
   ```cpp
   #define WIFI_SSID "nazwa_sieci"
   #define WIFI_PASS "haslo_sieci"
   ```
   Plik `secrets.h` jest dodany do `.gitignore`, dlatego nie powinien trafiać do repozytorium.
4. Podłącz wyświetlacz OLED przez magistralę I2C zgodnie z oznaczeniami SDA i SCL.
5. Podłącz czujnik SHT40 przez port QWIIC.
6. Podłącz przycisk do pinu `2`. Przy obecnym układzie wejścia przycisku w kodzie użyty jest tryb `INPUT`; preferowany jest układ z `INPUT_PULLUP` i przyciskiem łączącym pin z GND.
7. Ustaw adres wyświetlacza w `SCREEN_ADDRESS`. Domyślnie jest to `0x3C`.
8. W razie potrzeby zmień serwer NTP w zmiennej `timeClient`.
9. W `JSON.ino` ustaw współrzędne lokalizacji w zmiennej `WEATHER_PATH`.
10. Zmień nazwę miasta na ekranach pogody i wschodu oraz zachodu słońca, jeśli lokalizacja nie jest Warszawą.

## Pliki projektu

| Plik | Odpowiedzialność |
| --- | --- |
| `arduino_display_clock.ino` | Konfiguracja, setup, obsługa przycisku i główna pętla |
| `clock.ino` | Synchronizacja czasu i ekran zegara |
| `temperature.ino` | Ekran temperatury i wilgotności |
| `JSON.ino` | Pobieranie i parsowanie danych z Open-Meteo |
| `weather.ino` | Aktualna pogoda i opis kodu WMO |
| `rain.ino` | Opady, ciśnienie i UV |
| `sun.ino` | Wschód i zachód słońca |
| `forecast.ino` | Wykres prognozy temperatury |

## Znane kwestie i plan poprawek

- **Zmienić układ przycisku:** użyć `pinMode(buttonPin, INPUT_PULLUP)` i połączyć przycisk między pinem 2 a GND. Obecna logika reaguje na stan `HIGH`, a konfiguracja `INPUT_PULLUP` wymagałaby obsługi stanu `LOW`.
- **Usunąć lub zastąpić dane dostępowi:** zweryfikować lokalny plik `secrets.h` i w razie użycia rzeczywistych danych zmienić hasło Wi-Fi. Nie dodawać tego pliku do repozytorium.
- **Poprawić obsługę błędów czujnika:** po nieudanym `sht4.begin()` nie powinno wykonywać się odczytywania oraz ustawiania parametrów czujnika.
- **Skrócić długość opisów pogody:** część nazw kodów WMO może nie zmieścić się na jednym ekranie OLED.
- **Dodać timeouty i ponawianie połączenia Wi-Fi:** zapobiegają zawieszeniu urządzenia podczas utraty sieci.
- **Przenieść dane lokalizacji i nazwę miasta do jednego miejsca:** uniknie to konieczności ręcznej zmiany ich w wielu plikach.
- **Dodać prosty ekran statusu:** można pokazać stan Wi-Fi, ostatnią synchronizację czasu i ostatnią aktualizację pogody.
- **Poprawić komentarze o częstotliwości:** aktualna synchronizacja czasu to 30 minut, a ponawianie po błędzie następuje co 70 sekund.



## Licencja
MIT License dostępna w pliku LICENSE
## Dane
Weather data is provided by Open-Meteo API. For more information, visit [Open-Meteo](https://open-meteo.com/).


