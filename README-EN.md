# Arduino Display Clock

A desktop clock and multi-screen weather data display built with an Arduino Uno R4 WiFi, a 128 × 64 px OLED display, and an Adafruit SHT40 sensor.
It was created as a practical project for learning programming, Wi-Fi operation, the RTC library, the NTP protocol, sensors, and retrieving and processing JSON data.

<img src="Images/next2.jpeg" alt="Project photo" width="300">
<img src="Images/gif.GIF" alt="GIF showing the project in action" width="300">

## Detailed description and project goals

After starting, the device connects to a Wi-Fi network, retrieves the current time from an NTP server, and then maintains the clock using the RTC and the time calculated by the microcontroller with the `millis()` function. Time synchronization is performed every 30 minutes, and if the connection fails, the code retries every 7 seconds.

The project also includes:
- temperature and humidity readings from the Adafruit SHT40 sensor,
- current temperature, wind speed, and WMO weather code retrieved from the Open-Meteo API every 15 minutes,
- rain and snow precipitation information and atmospheric pressure,
- sunrise and sunset times,
- a temperature graph for the next six hours.

When connection problems occur, data is invalid, or the API is unavailable, the screen may display the message "No data!".

## My contribution to the project

During project planning, my goal was not to use AI without thinking: I wanted to build the base, write the code, and use AI for debugging when problems arose.
I used AI to debug code and search for solutions, but did not copy ready-made solutions.
I think I achieved this goal because I tried to write all of the source files myself and, in a few cases, used help from Claude to build complex functions such as the JSON parser or detecting daylight-saving and standard time.
Even if I did not write every part of the code myself, I read the code carefully and tried to understand how it works.

## Project screens

| Screen | Photo |
| --- | --- |
| Current hour, minute, second, and number of seconds elapsed since the beginning of the day. | <img src="Images/Screen1.jpeg" alt="Clock screen" width="300"> |
| Current temperature and humidity from the Adafruit SHT40 sensor. | <img src="Images/Screen2.jpeg" alt="SHT40 sensor screen" width="300"> |
| Current temperature from the Open-Meteo API for the configured location, WMO weather code, and wind speed. | <img src="Images/Screen3.jpeg" alt="Weather screen" width="300"> |
| Statistics concerning rain, snow, atmospheric pressure, and other conditions. | <img src="Images/Screen4.jpeg" alt="Precipitation screen" width="300"> |
| Sunrise and sunset times for the configured location. | <img src="Images/Screen5.jpeg" alt="Sunrise and sunset screen" width="300"> |
| Temperature forecast graph for the next six hours. | <img src="Images/Screen6.jpeg" alt="Temperature forecast screen" width="300"> |

Each screen has a separate graphical layout and is stored in its own `.ino` file. A button connected to pin 2 switches screens after every press.

## Parts list

| Part | Quantity | Price |
| --- | ---: | ---: |
| Arduino Uno R4 WiFi | 1 | ~PLN 120 |
| Button | 1 | - |
| Breadboard | 1 | ~PLN 5 |
| Wires and jumper cables | 1 set | ~PLN 10 |
| Resistor for the button circuit (e.g. 100 Ω) | 1 | - |
| 128 × 64 px monochrome OLED display compatible with Adafruit SSD1306 | 1 | ~PLN 20 |
| Adafruit SHT40 sensor | 1 | ~PLN 35 |
| QWIIC cable or connector | 1 | ~PLN 12 |
| USB-C cable | 1 | - |
| 3D-printed enclosure model with a place for the display | 1 | - |

## Libraries used

- `RTC`
- `NTPClient`
- `WiFiS3` or `WiFiC3`, depending on the board
- `WiFiUdp`
- `Wire`
- `Adafruit_GFX`
- `Adafruit_SSD1306`
- `Adafruit_SHT4x`
- `ArduinoJson`

## Operation diagram

1. Arduino starts the display and shows the `Connecting` message.
2. The board connects to the Wi-Fi network defined in `secrets.h`.
3. The time is retrieved from an NTP server and converted to local Polish time.
4. The `loop()` function switches screens and updates data.
5. The SHT40 sensor is read once per second.
6. Weather data from Open-Meteo is retrieved every 15 minutes using JSON without an API key.
7. The button switches between the six screens.

## Running the project

1. Download and extract the repository, then open `arduino_display_clock.ino` in the Arduino IDE.
2. Install all libraries listed in the “Libraries used” section.
3. Create a `secrets.h` file next to the `.ino` files and enter:
   ```cpp
   #define WIFI_SSID "network_name"
   #define WIFI_PASS "network_password"
   ```
   The `secrets.h` file is included in `.gitignore`, so it should not be added to the repository.

4. Connect the OLED display over I2C according to the SDA and SCL pins.
5. Connect the SHT40 sensor through the QWIIC port.
6. Connect the button to pin `2`. The current button input in the code uses `INPUT`. More information about a circuit with an external resistor is available in [The Robotics Backend - “Using an external resistor instead of Arduino INPUT_PULLUP”](https://roboticsbackend.com/arduino-input_pullup-pinmode/).
7. Set the display address in `SCREEN_ADDRESS`. The default address is `0x3C`.
8. If necessary, change the NTP server in the `timeClient` variable.
9. In `clock.ino`, set the appropriate values in the `isSummerTime` function so they match your time zone. Polish time is configured by default.
10. In `JSON.ino`, set the location coordinates in the `WEATHER_PATH` variable.
11. Change the city name on the weather and sunrise/sunset screens if the location is not Warsaw.

## Project startup notes

- The code uses `ArduinoJson` 6.21.1, which is compatible with Arduino IDE 2.3.0 and newer.

## Project source files

| File | Purpose |
| --- | --- |
| `arduino_display_clock.ino` | Configuration, setup, button handling, and the main loop |
| `clock.ino` | Time synchronization and clock screen |
| `temperature.ino` | Temperature and humidity screen |
| `JSON.ino` | Retrieving and parsing data from Open-Meteo |
| `weather.ino` | Current weather and WMO code description |
| `rain.ino` | Precipitation, pressure, and UV index |
| `sun.ino` | Sunrise and sunset |
| `forecast.ino` | Temperature forecast graph |

## 3D model

I designed a stand for the OLED display in Fusion that allows the display to be mounted vertically. The model is available in the STL file `3D Model.stl`.

Most 128 × 64 px OLED displays should fit this model. A PDF with the display dimensions is available in the repository under the name `Arduino Display Clock Drawing.pdf`.

<img src="Images/next.jpeg" alt="3D model photo" width="300">
<img src="Images/left.jpeg" alt="3D model photo - second view" width="300">

## License

**MIT License** is available in the `LICENSE` file.

## Data

Weather data is provided by the **Open-Meteo API**. For more information, visit [Open-Meteo](https://open-meteo.com/).
