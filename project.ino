#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>
// LCD Setup
LiquidCrystal_I2C lcd(0x27, 16, 2);
// Pin Definitions
#define button_pin_1 7
#define button_pin_2 4
#define Sensor_pin 12      // Rain sensor
#define Trig_pin_1 10
#define Echo_pin_1 11
#define Trig_pin_2 9
#define Echo_pin_2 8
#define IR_pin 2           // IR sensor
#define MQ135_pin 3        // Gas sensor
#define BIN_FULL_DISTANCE 3
int servoPin = 5;
Servo myServo;
// Previous states
int prevBin1State = 0;
int prevBin2State = 0;
void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  // Pin Modes
  pinMode(button_pin_1, INPUT_PULLUP);
  pinMode(button_pin_2, INPUT_PULLUP);
  pinMode(Trig_pin_1, OUTPUT);
  pinMode(Echo_pin_1, INPUT);
  pinMode(Trig_pin_2, OUTPUT);
  pinMode(Echo_pin_2, INPUT);
  pinMode(Sensor_pin, INPUT);
  pinMode(IR_pin, INPUT);
  pinMode(MQ135_pin, INPUT);

  myServo.attach(servoPin);
  // Startup message
  lcd.setCursor(0, 0);
  lcd.print("IOT WASTE SYS");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(2000);
  lcd.clear();
}
void loop() {
  // GSM Serial Monitor
  while (Serial.available()) {
    Serial.write(Serial.read());
  }
  // Sensor Readings
  bool wasteDetected = (digitalRead(IR_pin) == LOW);
  bool isWet = (digitalRead(Sensor_pin) == LOW);
  bool gasDetected = (digitalRead(MQ135_pin) == LOW);
  float distance1 = getUltrasonicDistance(Trig_pin_1, Echo_pin_1) * 0.0343 / 2;
  float distance2 = getUltrasonicDistance(Trig_pin_2, Echo_pin_2) * 0.0343 / 2;
  int bin1State = (distance1 <= BIN_FULL_DISTANCE) ? 1 : 0;
  int bin2State = (distance2 <= BIN_FULL_DISTANCE) ? 1 : 0;
  // LCD Display
  lcd.setCursor(0, 0);
  lcd.print("W:");
  lcd.print(wasteDetected ? "Y " : "N ");
  lcd.print("Wet:");
  lcd.print(isWet ? "Y " : "N ");
  lcd.print("Gas:");
  lcd.print(gasDetected ? "YES" : "NO ");
  lcd.setCursor(0, 1);
  lcd.print("B1:");
  lcd.print(bin1State ? "FULL " : "SPACE");
  lcd.print("B2:");
  lcd.print(bin2State ? "FULL" : "SPACE");
  // Automatic Servo Logic
  if (wasteDetected) {
    if (isWet) {
      myServo.write(180);
      delay(2000);
      myServo.write(90);
      delay(2000);
    } else {
      myServo.write(0);
      delay(2000);
      myServo.write(90);
      delay(2000);
    }
  }
  // SMS Alerts
  if (bin1State && !prevBin1State) {
    sms("Wet bin is FULL. Collection required!");
  }
  if (bin2State && !prevBin2State) {
    sms("Dry bin is FULL. Collection required!");
  }
  prevBin1State = bin1State;
  prevBin2State = bin2State;
  // Manual Buttons
  if (digitalRead(button_pin_1) == LOW) {
    myServo.write(0);
    delay(2000);
    myServo.write(90);
    delay(2000);
  }
  if (digitalRead(button_pin_2) == LOW) {
    myServo.write(180);
    delay(2000);
    myServo.write(90);
    delay(2000);
  }
  // Debug
  Serial.print("Gas Status: ");
  Serial.println(gasDetected ? "YES" : "NO");
  delay(500);
}
// Ultrasonic Function
long getUltrasonicDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  return pulseIn(echoPin, HIGH);
}
// GSM SMS Function
void sms(String message) {
  Serial.println("AT");
  delay(2000);
  Serial.println("AT+CMGF=1");
  delay(2000);
  Serial.println("AT+CMGS=\"+919381627712\"\r");
  delay(2000);
  Serial.print(message);
  Serial.write(26); // CTRL+Z
  delay(5000);
}
