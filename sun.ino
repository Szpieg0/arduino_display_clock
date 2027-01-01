const unsigned char sunIcon[] PROGMEM = {
  0x01, 0x80, 0x01, 0x80, 0x20, 0x04, 0x10, 0x08,
  0x03, 0xC0, 0x07, 0xE0, 0x0F, 0xF0, 0xCF, 0xF3,
  0xCF, 0xF3, 0x0F, 0xF0, 0x07, 0xE0, 0x03, 0xC0,
  0x10, 0x08, 0x20, 0x04, 0x01, 0x80, 0x01, 0x80
};

const unsigned char moonIcon[] PROGMEM = {
  0x07, 0xC0, 0x1F, 0xE0, 0x3F, 0x80, 0x7E, 0x00,
  0x7C, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0xF8, 0x00,
  0xF8, 0x00, 0xF8, 0x00, 0x7C, 0x00, 0x7E, 0x00,
  0x3F, 0x80, 0x1F, 0xE0, 0x07, 0xC0, 0x00, 0x00
};

void sunScreen(){
  if (needsRefresh == true){
    if (jsonError == false){
      display.clearDisplay();
      display.setTextSize(1);
      display.setCursor(0, 0);
      display.print(F("Sunrise and sunset"));
      display.setCursor(0,8);
      display.print(F(CITY_NAME));

      display.setTextSize(2);

      display.drawBitmap(0, 20, sunIcon, 16, 16, SSD1306_WHITE);
      display.setCursor(24, 20);
      display.print(sunriseStr);

      display.drawBitmap(0, 44, moonIcon, 16, 16, SSD1306_WHITE);
      display.setCursor(24, 44);
      display.print(sunsetStr);
      display.display();
      needsRefresh = false;
    }else{
      display.clearDisplay();
      display.setTextSize(2);
      display.setCursor(0,0);
      display.print(F("JSON ERROR"));
      display.display();
      needsRefresh = false;
    }
  } else {
  return;
  }
}