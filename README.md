# Arduino Display Clock

Projekt biurkowego zegara stworzony z Arduino Uno r4, wyświetlacza OLED 128x64px, czujników itp.
Stworzyłem go aby się czegoś nauczyć i mieć fajny gadżet na biurku do pracy.
image
## Dokładny opis i założenia projektu
Mój projekt to zegar który składa się z wielu ekranów które mona dowolnie dostosować do własnych potrzeb. Zegar posiada funkcje takie jak:
- wyświetlanie aktualnej godziny, minuty, sekundy i sekund które minęły tego dnia
- wyświetlanie aktualnej temperatury i wilgotności które zostały pobrane z czujnika DHT40
- aktualna temperatura która została pobrana z OpenMeteo API dla podanej w kodzie lokalizacji. Również na tym samym ekranie jest podany kod WMO i prędkość wiatru
- statystyki związane z deszczem i jego opadami
- wykres przedstawiający prognozę temperatury dla następnych  


 ## Części z których składa się projekt
 - Arduino R4 WiFi
 - guzik
 - płytka stykowa
 - kabelki
 - zworki
 - wyświetlacz 128x64px monochromatyczny. współpracujący z biblioteką Adafruit SSD1306
 - czujnik Adafruit SHT40
 - mały kabelek QUWIIC
 - kabel USB C
 - wydrukowany na 3D model na którym jest przyklejony wyświetlacz
 ## Wykorzystane w kodzie biblioteki
 - RTC
 - NTPClient
 - WiFiUdp
 - Wire
 - Adafruit_GFX
 - Adafruit_SSD1306
 - Adafruit_SHT4x
 - ArduinoJson
