# Arduino Display Clock

Projekt biurkowego zegara stworzony z Arduino Uno r4, wyświetlacza OLED 128x64px, czujników itp.
Stworzyłem go aby nauczyć się czegoś nowego i mieć fajny gadżet na biurku do pracy.
![Zdjęcie projektu](Images/next2.jpeg)

## Dokładny opis i założenia projektu
Mój projekt to wyświetlacz podłączony pod arduino który wyświetla różne ekrany z danymi które można przystosować do własnych potrzeb. 
Główną funkcją jest wyświetlanie aktualnej godziny z dużą dokładnością. Do tego wykorzystałem ESP32 które jest na płycie arduno r4 WiFi. 
Mikrokontroler na starcie urządzenia łączy się z siecią WiFi i pobiera aktualną godzinę, datę itp. z serwera NTP.
Dzięki temu zegar jest bardzo dokładny i nie wymaga ręcznej aktualizacji czasu.
Oprócz zegara mam też możliwość wyświetlania aktualnych danych z czujnika DHT40 podłączonego pod płytkę i aktualnych danych pogodowych pobranych z serwera OpenMeteo co 15 minut.


## Ekrany projektu

| Ekran | Zdjęcie |
| --- | --- |
| Godzina, minuta, sekunda oraz liczba sekund, które upłynęły od początku dnia. | ![Ekran zegara](Images/Screen1.jpeg) |
| Aktualna temperatura i wilgotność pobrana z czujnika Adafruit SHT40. | ![Ekran czujnika SHT40](Images/Screen2.jpeg) |
| Aktualna temperatura pobrana z API Open-Meteo dla podanej lokalizacji, kod pogody WMO oraz prędkość wiatru. | ![Ekran pogody](Images/Screen3.jpeg) |
| Statystyki dotyczące deszczu, opadów śniegu i ciśnienia. | ![Ekran opadów](Images/Screen4.jpeg) |
| Godzina wschodu i zachodu słońca dla podanej lokalizacji. | ![Ekran wschodu i zachodu słońca](Images/Screen5.jpeg) |
| Wykres prognozy temperatury na następne sześć godzin. | ![Ekran prognozy temperatury](Images/Screen6.jpeg) |

Każdy ekran posiada własny układ graficzny i jest wyświetlany w zależności od tego ile razy został naciśnięty przycisk który jest podłączony do Arduino.
Każdy ekran znajduje się w własnym pliku .ino



 ## Spis części z których składa się projekt:
 - Arduino R4 WiFi
 - guzik
 - płytka stykowa
 - kabelki
 - zworki
 - rezystor 100 ohm
 - wyświetlacz 128x64px monochromatyczny. współpracujący z biblioteką Adafruit SSD1306
 - czujnik Adafruit SHT40
 - mały kabelek QUWIIC
 - kabel USB C
 - wydrukowany na 3D model na którym jest przyklejony wyświetlacz

 ## Wykorzystane w kodzie biblioteki:
 - RTC
 - NTPClient
 - WiFiUdp
 - Wire
 - Adafruit_GFX
 - Adafruit_SSD1306
 - Adafruit_SHT4x
 - ArduinoJson

 ## Schemat działania
 Arduino na początku wczytuje wszystkie potrzebne biblioteki i uruchamia wyświetlacz. 
 Następnie łączy się z siecią WiFi a na ekranie pokazuje napis "Connecting..." 
 Po tym pobiera aktualną godzinę z serwera NTP. 
 Po poprawnej aktualizacji czasu w pętli loop wykonuje funkcje w zależności od aktywnego ekranu danych. 
 Również w każdej iteracji kodu aktualizuje zmienne aktualnej godziny i aktualnej pogody. 
 Aby poruszać się po ekranach danych należy nacisnąć przycisk który jest podłączony do Arduino.

