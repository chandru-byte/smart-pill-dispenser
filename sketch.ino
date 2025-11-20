#include <Wire.h>
#include <RTClib.h>
#include <ESP32Servo.h>


// ==== Hardware Setup ====
RTC_DS3231 rtc;
Servo servos[3];   // Three pill slots
const int servoPins[3] = {18, 19, 23};  // Servo pins
#define BUZZER_PIN 25
#define BUTTON_PIN 26

// ==== Schedule (HH, MM) ====
const int NUM_SLOTS = 3;

// Normal schedule (real use)
// int pillHours[NUM_SLOTS]   = {9, 14, 21};
// int pillMinutes[NUM_SLOTS] = {0, 0, 0};

// Fast test schedule (every 30 seconds)
int pillHours[NUM_SLOTS]   = {0, 0, 0};
int pillMinutes[NUM_SLOTS] = {0, 0, 0};

bool alreadyDispensed[NUM_SLOTS] = {false, false, false};
int lastDayChecked = -1;  // To reset daily

// ==== Setup ====
void setup() {
  Serial.begin(115200);

  // RTC
  if (!rtc.begin()) {
    Serial.println("Couldn't find RTC");
    while (1);
  }

  // Servos
  for (int i = 0; i < NUM_SLOTS; i++) {
    servos[i].attach(servoPins[i]);
    servos[i].write(0); // initial closed
  }

  // Buzzer + Button
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  Serial.println("✅ Smart Pill Dispenser Simulation Started");
}

// ==== Main Loop ====
void loop() {
  DateTime now = rtc.now();

  // Reset dispensing flags once per new day
  if (now.day() != lastDayChecked) {
    for (int i = 0; i < NUM_SLOTS; i++) {
      alreadyDispensed[i] = false;
    }
    lastDayChecked = now.day();
  }

  // --- FAST TEST MODE ---
  // Dispense every 30 seconds for simulation
  int testSlot = (now.second() / 30) % NUM_SLOTS;
  if (!alreadyDispensed[testSlot] && (now.second() % 30 == 0)) {
    dispensePill(testSlot, now);
    alreadyDispensed[testSlot] = true;
  }

  // Reset flags after each 30s cycle
  if (now.second() % 30 == 1) {
    for (int i = 0; i < NUM_SLOTS; i++) {
      alreadyDispensed[i] = false;
    }
  }

  delay(500);
}

// ==== Dispense Function ====
void dispensePill(int slot, DateTime now) {
  Serial.print("💊 Dispensing pill from slot ");
  Serial.println(slot);

  // Activate servo
  servos[slot].write(90);
  delay(1000);
  servos[slot].write(0);

  // Buzzer reminder
  for (int i = 0; i < 5; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(300);
    digitalWrite(BUZZER_PIN, LOW);
    delay(300);
  }

  // Wait for patient acknowledgment
  unsigned long start = millis();
  bool acknowledged = false;
  while (millis() - start < 10000) { // 10s window
    if (digitalRead(BUTTON_PIN) == LOW) {
      Serial.println("✅ Patient acknowledged pill intake.");
      acknowledged = true;
      break;
    }
  }

  if (!acknowledged) {
    Serial.println("⚠️ No acknowledgment received.");
  }

  // Log event
  Serial.print("📋 Log -> Slot: ");
  Serial.print(slot);
  Serial.print(" | Time: ");
  Serial.print(now.timestamp());
  Serial.print(" | Acknowledged: ");
  Serial.println(acknowledged ? "Yes" : "No");
}
