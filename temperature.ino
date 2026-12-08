void tempScreen(){
  display.clearDisplay();
  if (!sht4.begin(&Wire1)){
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