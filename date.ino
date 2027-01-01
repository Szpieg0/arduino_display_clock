void dateScreen() {
  
  if (millis() - lastDayCheckTime >= 150000UL){
    RTCTime currentTime = getLocalTime();
    int liveDay = currentTime.getDayOfMonth();
    lastDayCheckTime = millis();
    if (liveDay != systemDay){
      needsRefresh = true;
    }
  }

  if (needsRefresh == true){
    if (syncEpoch == 0) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0,0);
    display.print(F("Not synced..."));
    display.setTextSize(4);
    display.setCursor(0, 15);
    display.print(F("--:--"));
    display.display();
    needsRefresh = true;
    return;
    }
    RTCTime currentTime = getLocalTime();  //localTime is in clock.ino
    int currentDayOfMonth = currentTime.getDayOfMonth();
    int currentYear = currentTime.getYear();
    Month currentMonth = currentTime.getMonth();  //enum
    DayOfWeek currentDayOfWeek = currentTime.getDayOfWeek();
    int numberOfMonth = Month2int(currentTime.getMonth());

    systemDay = currentTime.getDayOfMonth();

    int daysInYear = 0;

    if (isLeapYear(currentYear)) {
      daysInYear = 365 + 1;
      } else {
      daysInYear = 365;
    }

    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.print(dayOfYear(currentDayOfMonth, numberOfMonth, currentYear));
    display.print(F("/"));
    display.print(daysInYear);

    display.setCursor(18,10);
    display.setTextSize(3);
    display.print(twoDigits(currentDayOfMonth));
    display.print(".");
    display.print(twoDigits(numberOfMonth));

    display.setTextSize(1);
    display.setCursor(100,0);
    display.print(currentYear);

    display.setTextSize(2);
    display.setCursor(0,34);
    display.print(dayName(currentDayOfWeek));

    display.drawRect(0, 52, 110, 8, SSD1306_WHITE);
    display.fillRect(1, 53, percentOfYear(dayOfYear(currentDayOfMonth, numberOfMonth, currentYear), daysInYear), 6, SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(113,52);
    if (map(dayOfYear(currentDayOfMonth, numberOfMonth, currentYear), 0, daysInYear, 0, 100) == 100){
      display.print(F("NY"));
    }else{
    display.print(twoDigits(map(dayOfYear(currentDayOfMonth, numberOfMonth, currentYear), 0, daysInYear, 0, 100)));
    }

    display.display();
    needsRefresh = false;
  } else {
    return;
  }
}

const char* dayName(DayOfWeek day) {
  switch (day) {
    case DayOfWeek::MONDAY:  return "Monday";
    case DayOfWeek::TUESDAY: return "Tuesday";
    case DayOfWeek::WEDNESDAY:  return "Wednesday";
    case DayOfWeek::THURSDAY: return "Thursday";
    case DayOfWeek::FRIDAY:  return "Friday";
    case DayOfWeek::SATURDAY: return "Saturday";
    case DayOfWeek::SUNDAY: return "Sunday";
    default: return "?";
  }
}

const int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

bool isLeapYear(int year){
  if ((year % 4 == 0  && year % 100 != 0) || (year % 400 == 0)) {
   return true;
  } else {
   return false;
  }
}

int dayOfYear(int day, int month, int year){

  int leap = 0;
  if (isLeapYear(year) && month > 2){
    leap = 1;
  } else {
    leap = 0;
  }

  int i;
  int monthSum = 0;
  int suma;

  for (i = 0; i < month - 1; ++i){
    monthSum += daysInMonth[i];
  }

  suma = day + monthSum + leap;
  return suma;
}

int percentOfYear(int days, int total){
  return(map(days, 0, total, 0, 110));
}
