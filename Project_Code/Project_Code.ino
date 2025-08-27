#include <LiquidCrystal.h>

// LCD pins: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Pin definitions
#define ENTRY_SENSOR  8
#define EXIT_SENSOR   9
#define RELAY         10  // Relay module input

int peopleCount = 0;

// Previous states of sensors
int lastEntryState = HIGH;
int lastExitState  = HIGH;

// Debounce timing
unsigned long lastEntryTime = 0;
unsigned long lastExitTime  = 0;
const unsigned long debounceDelay = 200; // ms

// To reduce LCD flicker
int lastShownCount = -1;

void setup() {
  lcd.begin(16, 2);
  lcd.print("Visitor Counter");
  delay(2000);

  pinMode(ENTRY_SENSOR, INPUT);
  pinMode(EXIT_SENSOR, INPUT);
  pinMode(RELAY, OUTPUT);

  // Relay OFF initially (for active LOW relay)
  digitalWrite(RELAY, HIGH);

  lcd.clear();
  showCount();
}

void loop() {
  unsigned long currentTime = millis();

  int entryState = digitalRead(ENTRY_SENSOR);
  int exitState  = digitalRead(EXIT_SENSOR);

  // Entry detection
  if (entryState != lastEntryState) {
    if (currentTime - lastEntryTime > debounceDelay) {
      lastEntryTime = currentTime;
      if (entryState == LOW) { 
        peopleCount++;
        showCount();
      }
    }
    lastEntryState = entryState;
  }

  // Exit detection
  if (exitState != lastExitState) {
    if (currentTime - lastExitTime > debounceDelay) {
      lastExitTime = currentTime;
      if (exitState == LOW && peopleCount > 0) {
        peopleCount--;
        showCount();
      }
    }
    lastExitState = exitState;
  }

  controlRelay();
}

// Update LCD
void showCount() {
  if (peopleCount != lastShownCount) {
    lcd.clear();
    if (peopleCount == 0) {
      lcd.print("Nobody In Room");
      lcd.setCursor(0, 1);
      lcd.print("Light is Off");
    } else {
      lcd.print("People In Room:");
      lcd.setCursor(0, 1);
      lcd.print(peopleCount);
    }
    lastShownCount = peopleCount;
  }
}

// Control relay (bulb)
void controlRelay() {
  if (peopleCount == 0) {
    digitalWrite(RELAY, HIGH);  // OFF (active LOW relay)
  } else {
    digitalWrite(RELAY, LOW);   // ON
  }
}
