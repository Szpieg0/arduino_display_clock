//IFs for arduino board
#if defined(ARDUINO_PORTENTA_C33)
#include <WiFiC3.h>
#elif defined(ARDUINO_UNOWIFIR4)
#include <WiFiS3.h>
#endif
//libraries
#include "RTC.h"
#include <NTPClient.h>
#include <WiFiUdp.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "Adafruit_SHT4x.h"
#include <ArduinoJson.h>
#include "secrets.h"

#define LATITUDE "52.2297" //Here you can add your coordinates for Open-Meteo
#define LONGITUDE "21.0122"
#define CITY_NAME "Warsaw"

#define WIRE Wire1. //Wire1 for QWIIC and Wire for normal I2C connection with temp sensor

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C //For my OLED display
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

//Loading Icon below the "Connecting" screen
const unsigned char loadingIcon[] PROGMEM = {
  0x00, 0x07, 0x00, 0x00,
  0x00, 0x1F, 0xC0, 0x00,
  0x00, 0x3F, 0xE0, 0x00,
  0x00, 0xFF, 0xF0, 0x00,
  0x01, 0xFF, 0xFC, 0x00,
  0x03, 0xFF, 0xFE, 0x00,
  0x07, 0xFF, 0xFF, 0x00,
  0x0F, 0xFF, 0xFF, 0x80,
  0x1F, 0xE3, 0xBF, 0xC0,
  0x3F, 0xCF, 0x87, 0xE0,
  0x3F, 0x3F, 0xFF, 0xE0,
  0x7F, 0xF7, 0xBF, 0xF0,
  0x7F, 0xF7, 0xBF, 0xF0,
  0xFF, 0xFF, 0xF3, 0xF8,
  0xFF, 0x7D, 0xF5, 0xF8,
  0xFC, 0x7F, 0xE5, 0xF8,
  0xFD, 0xBF, 0xED, 0xF8,
  0xFD, 0xBF, 0xED, 0xF8,
  0x7D, 0x9F, 0x0D, 0xF0,
  0x3C, 0xE0, 0x7B, 0xE0,
  0x1F, 0x3F, 0xFB, 0xC0,
  0x0F, 0x9F, 0xF3, 0x80,
  0x07, 0xCF, 0xC7, 0x00,
  0x03, 0xF0, 0x1E, 0x00,
  0x01, 0xFF, 0xFC, 0x00,
  0x00, 0xFF, 0xF8, 0x00,
  0x00, 0x3F, 0xE0, 0x00,
  0x00, 0x1F, 0xC0, 0x00,
  0x00, 0x07, 0x00, 0x00
};

WiFiUDP Udp;
const char* ntpServers[] = {"time.google.com", "time.cloudflare.com", "pl.pool.ntp.org", "tempus1.gum.gov.pl"};
const int ntpServerCount = 4;

NTPClient timeClient(Udp, ntpServers[0], 0, 60000);

Adafruit_SHT4x sht4 = Adafruit_SHT4x();

//Button
const int buttonPin = 2; 
bool lastButtonState = false;

bool needsRefresh = true;
int systemDay;
unsigned long lastDayCheckTime;

const int timeZone = 1; // Here you can set your time zone eg. +1
//variables for time sync
int lastSecond = -1;
unsigned long lastTempReading = 0;
unsigned long lastSync = 0;
time_t syncEpoch = 0;
unsigned long syncMillis = 0;
bool timeSynced = false;

const unsigned long SYNC_INTERVAL = 1800000UL;   // 30 min
const unsigned long RETRY_INTERVAL = 5500UL;    // 5,5s

const unsigned long tempInterval = 1000;  //1 second

const unsigned long WEATHER_INTERVAL = 900000UL;   // 15 minutes
const unsigned long WEATHER_RETRY    = 60000UL;    // 1 min after error

const int screens = 6; // number of screens - 1
int screenState = 0;

bool connectToWiFi(unsigned long timeoutMs = 20000);

//temp variables
float liveTemp;
float liveHumi;

void setup(){
  Serial.begin(115200);
  WIRE.begin();
  pinMode(buttonPin, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);

  display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS);
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(4, 10);
  display.println(F("Connecting"));
  display.drawBitmap(50, 33, loadingIcon, 29, 29, SSD1306_WHITE);
  display.display();

  if (!connectToWiFi()) {
  display.clearDisplay();
  display.setCursor(0, 20);
  display.println(F("No WiFi"));
  display.display();
  delay(4000);
  }

  timeClient.begin();
  timeSynced = syncTime();
  lastSync = millis();
  if (!sht4.begin(&WIRE)) {
    display.clearDisplay();
    display.println(F("SHT40 err."));
    display.display();
    delay(4000);
  }
  sht4.setPrecision(SHT4X_MED_PRECISION);
  sensors_event_t humidity, temp;
  sht4.getEvent(&humidity, &temp);
  liveTemp = temp.temperature;
  liveHumi = humidity.relative_humidity;
  clockScreen();
}


void loop() {
  if (digitalRead(buttonPin) == LOW && lastButtonState == true){
    lastButtonState = false;
  }
  if (digitalRead(buttonPin) == HIGH && lastButtonState == false){
    if(screenState < screens){
      screenState++;
    } else{
      screenState = 0;
    }
    needsRefresh = true;
    lastButtonState = true;
  }
  //Screen Switch
  switch (screenState){
    case 0: {
      int sec = utcNow() % 60;
      if (sec != lastSecond) {
        lastSecond = sec;
        clockScreen();
      }
      break;
      }
    case 1: {
      if (millis() - lastTempReading >= tempInterval) {
        lastTempReading = millis();
        sensors_event_t humidity, temp;
        sht4.getEvent(&humidity, &temp);
        liveTemp = temp.temperature;
        liveHumi = humidity.relative_humidity;
        tempScreen();
        }
        break;
      }
    case 2: {
      dateScreen();
      break;
    }
    case 3: {
      weatherScreen();
      break;
      }
    case 4: {
      rainScreen();
      break;
      }
    case 5: {
      sunScreen();
      break;
      }
    case 6: {
      forecastScreen();
      break;
    }
  
  }
  
  maintainTime();
  maintainWeather();
}


bool connectToWiFi(unsigned long timeoutMs) {
  unsigned long start = millis();
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - start > timeoutMs) {
      Serial.println("WiFi timeout");
      return false;
    }
    delay(500);
  }
  unsigned long ipStart = millis();
  while (WiFi.localIP() == IPAddress(0, 0, 0, 0) && millis() - ipStart < 5000) {
    delay(100);
  }
  if (WiFi.localIP() == IPAddress(0, 0, 0, 0)) {
    Serial.println("No IP address");
    return false;
  }
  Serial.println("Connected");
  return true;
}