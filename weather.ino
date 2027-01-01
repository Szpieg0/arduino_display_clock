void weatherScreen() {
  if (!needsRefresh) return;

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(F(CITY_NAME));

  if (!weatherValid || jsonError) {
    display.setCursor(0, 28);
    display.setTextSize(2);
    display.print(F("No data!"));
  } else {
    display.setTextSize(3);
    display.setCursor(0, 14);
    display.print(weatherTemp, 1);
    display.drawCircle(display.getCursorX() + 4, 14, 3, SSD1306_WHITE);
    display.setCursor(display.getCursorX() + 12, 14);
    display.print(F("C"));

    display.setTextSize(1);
    display.setCursor(0, 40);
    display.print(F("WMO Code: "));
    display.setCursor(0, 48);
    display.print(weatherCodeText(weatherCode));

    display.setCursor(0, 57);
    display.print(F("Wind : "));
    display.print(weatherWind, 0);
    display.print(F(" km/h"));
  }

  display.display();
  needsRefresh = false;
}