#include <LiquidCrystal.h>
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);
const int soilPin = A0;
const int waterPin = A1;
const int ledPin = 13;
int soilValue, waterValue;
void setup() {
 pinMode(ledPin, OUTPUT);
 lcd.begin(16, 2);
 Serial.begin(9600);
}
void loop() {
 soilValue = analogRead(soilPin);
 waterValue = analogRead(waterPin);
if (soilValue > 700) { // Soil is DRY
if (waterValue > 500) {
 // Watering condition satisfied
 lcd.print("Watering... ");
 digitalWrite(ledPin,HIGH);
}

else {
// No water available
lcd.print("Tank Empty! ");
digitalWrite(ledPin,LOW);
}
}
else {
 // Soil already moist
 lcd.print("No water needed ");
}
}