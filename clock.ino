//Main Clock Screen
void clockScreen(){
  if (syncTimeErrorScreen == true){
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0,0);
    display.print(F("syncTime error!!!"));
    display.display();
    return;
  }
  if (syncEpoch == 0) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0,0);
    display.print(F("Not synced..."));
    display.setTextSize(4);
    display.setCursor(0, 15);
    display.print(F("--:--"));
    display.display();
    return;
}
  RTCTime currentTime = getLocalTime();  //Class for Live Time
  int currentHour = currentTime.getHour();
  int currentMinutes = currentTime.getMinutes();
  int currentSeconds = currentTime.getSeconds();
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(secondsToday());
  display.setTextSize(4);
  display.setCursor(0, 15);
  display.print(formatTime(currentHour, currentMinutes));
  display.setTextSize(1);
  display.setCursor(115, 50);
  display.print(twoDigits(currentSeconds));
  display.drawCircle(display.getCursorX(), 60, 18, SSD1306_WHITE);
  display.display();
}

void maintainTime() {                // true            false
  unsigned long interval = timeSynced ? SYNC_INTERVAL : RETRY_INTERVAL; // If timeSynced is true than interval is SYNC_INTERVAL etc.
  if (millis() - lastSync < interval) return;
  lastSync = millis();

  display.fillCircle(0, 60, 3, SSD1306_WHITE);
  display.display();

  if (WiFi.status() != WL_CONNECTED) {
    if (!connectToWiFi(5000)) {
      return;
    }
  }

  timeClient.end();
  timeClient.begin();

  if (syncTime()) {
    timeSynced = true;
    syncTimeErrorScreen = false;
  } else {
    syncTimeErrorScreen = true;
  }
}

String formatTime(int hour, int minute) {
  return twoDigits(hour) + ":" + twoDigits(minute);
}


bool syncTime() {
  for (int i = 0; i < 3; i++) {
    if (timeClient.forceUpdate()) {
      syncEpoch = timeClient.getEpochTime();
      syncMillis = millis();
      return true;
    }
    delay(700);
  }
  return false;
}


bool isSummerTime(int y, int m, int d, int h) {   // All in UTC
  if (m < 3 || m > 10) return false;
  if (m > 3 && m < 10) return true;
  if (m == 3) {
    int lastSun = 31 - (5 * y / 4 + 4) % 7;
    return d > lastSun || (d == lastSun && h >= 1);
  }
  int lastSun = 31 - (5 * y / 4 + 1) % 7;          // October
  return d < lastSun || (d == lastSun && h < 1);
}
RTCTime getLocalTime() {
  RTCTime utc(utcNow());
  bool summer = isSummerTime(utc.getYear(), Month2int(utc.getMonth()), utc.getDayOfMonth(), utc.getHour());
  time_t local = utc.getUnixTime() + (summer ? 7200 : 3600);
  return RTCTime(local);
}


time_t utcNow() {               //utcNow is using millis() as the most accurate clock on arduino board
  return syncEpoch + (millis() - syncMillis) / 1000;
}

String twoDigits(int value) {
  if (value < 10) {
    return "0" + String(value);
  }
  return String(value);
}

unsigned long secondsToday(){
  RTCTime t = getLocalTime();
  unsigned long seconds = t.getHour() * 3600UL + t.getMinutes() * 60UL + t.getSeconds();
  return(seconds);
}