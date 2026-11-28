void weatherScreen(){
  if (needsRefresh == true){
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0,0);
  display.print(F("Warsaw"));

  if(!weatherValid){
    display.setCursor(0, 28);
    display.print(F("No data!"));
    display.display();
    needsRefresh = false;
    return;
  }

  display.setTextSize(3);
  display.setCursor(0, 14);
  display.print(weatherTemp, 1);
  display.drawCircle(display.getCursorX() + 4, 16, 3, SSD1306_WHITE);
  display.setCursor(display.getCursorX() + 12, 14);
  display.print(F("C"));

  display.setTextSize(1);
  display.setCursor(0, 44);
  display.print("WMO Code: ");
  display.setCursor(display.getCursorX() + 4,44);
  display.print(weatherCodeText(weatherCode));

  display.setCursor(0, 56);
  display.print(F("Wind : "));
  display.print(weatherWind, 0);
  display.print(F(" km/h"));
  display.display();
  needsRefresh = false;
  } else {
    return;
  }
}




void forecastScreen(){
  if (needsRefresh == true){
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(F("Next 6 h forecast:"));

  if (!weatherValid){
    display.setCursor(0, 28);
    display.setTextSize(2);
    display.print(F("No data!"));
    display.display();
    needsRefresh = false;
    return;
  }

  float tMin = hourlyTemp[0];
  float tMax = hourlyTemp[0];
  for (int i = 1; i < 6; i++){
    if (hourlyTemp[i] < tMin) tMin = hourlyTemp[i];
    if (hourlyTemp[i] > tMax) tMax = hourlyTemp[i];
  }
  float range = tMax - tMin;
  if (range < 2) range = 2;

  int prevX = 0;
  int prevY = 0;
  for (int i = 0; i < 6; i++){
    int x = 14 + i * 20;
    int y = 46 - (int)((hourlyTemp[i] - tMin) * 26 / range);

    if (i > 0) display.drawLine(prevX, prevY, x, y, SSD1306_WHITE);
    display.fillCircle(x, y, 2, SSD1306_WHITE);

    display.setCursor(x - 6, y - 10);          // temp above cursor
    display.print((int)round(hourlyTemp[i]));

    display.setCursor(x - 5, 56);              // hour on the bottom
    if (hourlyHour[i] < 10) display.print(F("0"));
    display.print(hourlyHour[i]);

    prevX = x;
    prevY = y;
  }

  display.display();
  needsRefresh = false;
  } else {
    return;
  }
}