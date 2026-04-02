// We need these two libraries:
// LiquidCrystal → to talk to the LCD screen
// Servo         → to control the gate motor
#include <LiquidCrystal.h>
#include <Servo.h>

// --- LCD SETUP ---
// We tell the LCD which Arduino pins it's connected to
// Order is always: (RS, E, D4, D5, D6, D7)
// These pin numbers come directly from the wiring table in the lab sheet
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// --- SERVO SETUP ---
// Just create a servo object, we'll link it to a pin later in setup()
Servo gateServo;

// --- SENSOR PINS ---
// Each IR sensor is connected to one digital pin on the Arduino
// We use const int because these values never change during the program
const int gateIR  = 7;  // detects if a car is waiting at the entrance
const int slot1IR = 8;  // detects if slot 1 is occupied
const int slot2IR = 9;  // detects if slot 2 is occupied

// --- GATE ANGLES ---
// A servo motor moves to a specific angle (0° to 180°)
// 90°  = barrier is up   → gate open
// 180° = barrier is down → gate closed
const int GATE_OPEN   = 90;
const int GATE_CLOSED = 180;


// ================================================================
// SETUP — runs only ONCE when the Arduino powers on
// ================================================================
void setup() {

  // Link the servo object to pin 6
  // Without attach(), the servo won't respond to any commands
  gateServo.attach(6);

  // Start with gate closed so no car sneaks in on boot
  gateServo.write(GATE_CLOSED);

  // Tell Arduino these pins are INPUTS (reading sensor signals, not sending)
  pinMode(gateIR,  INPUT);
  pinMode(slot1IR, INPUT);
  pinMode(slot2IR, INPUT);

  // Start the LCD → 16 columns, 2 rows
  lcd.begin(16, 2);

  // Start serial so we can debug in the Serial Monitor
  // 9600 is the standard baud rate, both sides must match
  Serial.begin(9600);

  // Wipe the screen clean at start
  lcd.clear();
}


// ================================================================
// LOOP — runs FOREVER after setup()
// ================================================================
void loop() {

  // Read each sensor
  // digitalRead() returns LOW(0) or HIGH(1)
  // LOW  = no car / slot is free
  // HIGH = car present / slot is occupied
  int carAtGate = digitalRead(gateIR);
  int slot1Busy = digitalRead(slot1IR);
  int slot2Busy = digitalRead(slot2IR);

  // Clear screen every loop so old text doesn't stay on screen
  lcd.clear();


  // -----------------------------------------------
  // CASE 1: No car at the gate → do nothing
  // -----------------------------------------------
  if (carAtGate == LOW) {

    lcd.setCursor(0, 0);        // row 0, column 0 → top left
    lcd.print("No Car Detected");
    gateServo.write(GATE_CLOSED);
    Serial.println("No Car Detected");

  }

  // -----------------------------------------------
  // CASE 2: Car is waiting at the gate
  // -----------------------------------------------
  else {

    lcd.setCursor(0, 0);
    lcd.print("Car Detected");
    Serial.println("Car Detected");

    // Convert to booleans — easier to read than LOW/HIGH
    // true  = slot is free
    // false = slot is taken
    bool slot1Free = (slot1Busy == LOW);
    bool slot2Free = (slot2Busy == LOW);


    // --- At least one slot is available → let the car in ---
    if (slot1Free || slot2Free) {

      gateServo.write(GATE_OPEN);   // lift the barrier

      lcd.setCursor(0, 1);          // move to second row for status

      if (slot1Free && slot2Free) {
        // Both slots empty
        lcd.print("S1 & S2 Free");
        Serial.println("S1 & S2 Free");

      } else if (slot1Free) {
        // Only slot 1 is empty
        lcd.print("Slot1 Free");
        Serial.println("Slot1 Free");

      } else {
        // Only slot 2 is empty
        lcd.print("Slot2 Free");
        Serial.println("Slot2 Free");
      }

    }

    // --- Both slots are full → block the car ---
    else {
      gateServo.write(GATE_CLOSED); // keep barrier down
      lcd.setCursor(0, 1);
      lcd.print("Parking Full");
      Serial.println("Parking Full");
    }
  }

  // Wait half a second before reading sensors again
  // Avoids screen flickering and sensor noise
  delay(500);
}