**🇵🇱Polish version of README is available [here](README.md)**

# Arduino Display Clock

A desktop clock and multi-screen data display, including weather information, built with an Arduino Uno R4 WiFi, a 128 x 64 px OLED display, and an Adafruit SHT40 sensor.
It was created as a practical project for gaining new skills in programming, Wi-Fi operation, the RTC library, the NTP protocol, sensors, and retrieving and processing JSON data.

<img src="Images/next2.jpeg" alt="Project photo" width="300">
<img src="Images/gif.GIF" alt="GIF showing the completed project in operation" width="300">

## Detailed description and project assumptions

After starting, the device connects to a Wi-Fi network, retrieves the current time from an NTP server, and then maintains the clock using the retrieved time and the time calculated by the microcontroller through the `millis()` function. Time synchronization is performed every 30 minutes; if the connection is unavailable, the code retries every 5.5 seconds.

The project also includes:
- temperature and humidity readings from the Adafruit SHT40 sensor, connected to the Arduino through the QWIIC port,
- current temperature, wind speed, and the WMO weather code retrieved from the Open-Meteo API every 15 minutes,
- rain and snow precipitation information and atmospheric pressure,
- sunrise and sunset times for the specified location,
- a temperature graph for the next six hours.

When the connection changes, data is invalid, or the API is unavailable, the screen should display the message "No data!".

## My contribution to the project

During project development, I followed the principle that AI should be used as a helper, not as something that writes the entire code for me.
I think I achieved this goal, because I tried to write all of the files myself and, in a few cases, used help from Claude to build complex functions such as the JSON parser and detecting daylight-saving or standard time.
Even when I did not write certain parts of the code myself, I read them carefully and tried to understand how they work, so I could understand how my own project operates.
I also cannot deny that I discussed the operation of several libraries with Gemini and Claude in order to understand how everything works for the future. In total, I spent 13 hours creating the project, during which I refreshed much of my C++ and Arduino knowledge and learned many new things.

## Project screens

| Screen | Photo |
| --- | --- |
| Hour, minute, second, and the number of seconds elapsed since the beginning of the day. | <img src="Images/Screen1.jpeg" alt="Clock screen" width="300"> |
| Current temperature and humidity percentage from the Adafruit SHT40 sensor. | <img src="Images/Screen2.jpeg" alt="SHT40 sensor screen" width="300"> |
| Current temperature from the Open-Meteo API for the specified location, WMO weather code, and wind speed. | <img src="Images/Screen3.jpeg" alt="Weather screen" width="300"> |
| Rain and snow precipitation, pressure, and other statistics. | <img src="Images/Screen4.jpeg" alt="Precipitation screen" width="300"> |
| Sunrise and sunset times for the specified location. | <img src="Images/Screen5.jpeg" alt="Sunrise and sunset screen" width="300"> |
| Temperature forecast graph for the next six hours. | <img src="Images/Screen6.jpeg" alt="Temperature forecast screen" width="300"> |

Each screen has its own graphical layout and is contained in a separate `.ino` file. A button connected to pin 2 switches screens after each press.

## Parts list

| Part | Quantity | Price |
| --- | ---: | ---: |
| Arduino Uno R4 WiFi | 1 | ~PLN 120 |
| Button | 1 | - |
| Breadboard | 1 | - |
| Wires and jumper cables | 1 set | - |
| Resistor for the button circuit (for example, 100 Ω) | 1 | - |
| 1.1-inch monochrome OLED display, 128 x 64 px, compatible with Adafruit SSD1306 | 1 | ~PLN 20 |
| Adafruit SHT40 sensor | 1 | ~PLN 35 |
| QWIIC cable | 1 | ~PLN 12 |
| USB-C cable | 1 | - |
| 3D-printed enclosure model with space for the display | 1 | - |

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
3. The time is downloaded from an NTP server and converted to local Polish time.
4. The `loop()` function handles screen switching and data updates.
5. The SHT40 sensor is read every second.
6. Weather data from Open-Meteo is downloaded every 15 minutes in JSON format without an API key.
7. The button switches between six screens.

## Running the project

1. Download and extract the repository, then open `arduino_display_clock.ino` in the Arduino IDE.
2. Install all libraries listed in the “Libraries used” section.
3. Create a `secrets.h` file next to the `.ino` files and enter:
   ```cpp
   #define WIFI_SSID "network_name"
   #define WIFI_PASS "network_password"
   ```
   *The `secrets.h` file is included in `.gitignore`, so it should not be committed to a public repository.*

4. Connect the OLED display over I2C according to the SDA and SCL pin labels.
5. Connect the SHT40 sensor through the QWIIC port.
6. Connect the button to pin `2`. In the current button circuit, the code uses the `INPUT` mode. More information about a circuit with an external resistor is available on [The Robotics Backend - “Using an external resistor instead of Arduino INPUT_PULLUP”](https://roboticsbackend.com/arduino-input_pullup-pinmode/).
7. Set the display address in `SCREEN_ADDRESS`. The default is `0x3C`.
8. If necessary, change the NTP server in the `timeClient` variable. By default, four servers are configured.
9. In `clock.ino`, set the appropriate values in the `isSummerTime` function to match your time zone. It is configured for Polish time by default.
10. In `JSON.ino`, set the coordinates of your location in the `WEATHER_PATH` variable.
11. Change the city name on the weather and sunrise/sunset screens if the location is not Warsaw.

## Project startup notes

- The code uses `ArduinoJson` version 6.21.1, which is compatible with Arduino IDE 2.3.0 and newer.
- It is recommended to use an NTP server located near your location to obtain a more accurate time.
- If you do not have a QWIIC cable, you can of course modify the code slightly and connect the SHT40 sensor through the I2C bus.

## Project source files

| File | Purpose |
| --- | --- |
| `arduino_display_clock.ino` | Configuration, setup, button handling, and the main loop |
| `clock.ino` | Time synchronization and clock screen |
| `temperature.ino` | Temperature and humidity screen |
| `JSON.ino` | Downloading and parsing data from Open-Meteo |
| `weather.ino` | Current weather and WMO code description |
| `rain.ino` | Precipitation, pressure, and UV index |
| `sun.ino` | Sunrise and sunset |
| `forecast.ino` | Temperature forecast graph |

## Some problems encountered during project development

- Problem with time updates through NTP servers. When I used one server, after the board was restarted following a longer period, the display always showed an NTP error. I solved this problem only after making many changes, increasing the wait time, and adding several NTP servers that are tried in sequence.
- I had not previously worked much with JSON parsing, so Claude helped significantly with this module. I studied its code and tried to understand it. It was definitely faster than searching the documentation and examples independently.
- When time synchronization did not work correctly, the time module counted from January 1, 1970.
- Text in some places did not fit on the display, so I had to shorten it or change the graphical layout.
- I added an external resistor to the button circuit, and it now works correctly.
- In some places, I had to add a `bool needsRefresh` variable so the screen was not burdened by continuous refreshing.
- The internal RTC clock was very inaccurate because it gained one or two seconds every minute. I switched to time synchronization through NTP and then calculating the time entirely from `millis()`, so the clock is now very accurate and does not require calibration.

## 3D model

I designed a stand for my OLED display in Fusion that allows the display to be mounted in a horizontal position. The model is available in the STL file `3D Model.stl`.

I think most 128 x 64 px, 1.1-inch OLED displays will fit this model. The PDF containing the stand dimensions is available in the repository as `Arduino Display Clock Drawing.pdf`.

<img src="Images/next.jpeg" alt="3D model photo" width="300">
<img src="Images/left.jpeg" alt="Second photo of the 3D model" width="300">

## License

**MIT License** is available in the `LICENSE` file.

## Data

Weather data is provided by the **Open-Meteo API**. For more information, visit [Open-Meteo](https://open-meteo.com/).
