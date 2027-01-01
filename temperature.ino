void tempScreen(){
  display.clearDisplay();
  if (shtErr == true){
    display.setCursor(0,17);
    display.setTextSize(4);
    display.print(F("Error"));
    display.setCursor(0,50);
    display.setTextSize(1);
    display.print(F("Wire1 isn't connected"));
  }else {
  display.setTextSize(3);
  display.setCursor(0,10);
  display.print(liveTemp, 1);
  display.drawCircle(display.getCursorX() + 4, 13, 3, SSD1306_WHITE);
  display.setCursor(display.getCursorX() + 12, 10);
  display.print(F("C"));
  display.setCursor(0,35);
  display.print(liveHumi, 1);
  display.print(" %");
  }

  display.display();
}

void updateSht() {
  if (shtErr) {
    if (millis() - lastTempReadingErr < 3000UL) {
      return;
    }
    lastTempReadingErr = millis();
    if (!sht4.begin(&WIRE)) {
      return;
    }
    sht4.setPrecision(SHT4X_MED_PRECISION);
    shtErr = false;
  }
  sensors_event_t humidity, temp;
  if (!sht4.getEvent(&humidity, &temp)) {
    shtErr = true;
    lastTempReadingErr = millis();
    return;
  }
  liveTemp = temp.temperature;
  liveHumi = humidity.relative_humidity;
}