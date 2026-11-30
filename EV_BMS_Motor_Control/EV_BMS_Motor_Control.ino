#include <LiquidCrystal.h>

// LCD: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(2, 3, 4, 6, 9, 10);

// L293D motor driver
const int EN = 5;
const int IN1 = 7;
const int IN2 = 8;

// Inputs
const int MOTOR_POT   = A0; // Direction and speed
const int BATTERY_POT = A1; // Simulated pack voltage
const int CURRENT_POT = A2; // Simulated current
const int TEMP_PIN    = A3; // TMP36 output

// Educational simulation limits for a 3S Li-ion pack
const float LOW_LIMIT = 9.0;
const float HIGH_LIMIT = 12.6;
const float CURRENT_LIMIT = 3.0;
const float TEMP_LIMIT = 45.0;

const int CENTER = 512;
const int DEAD_ZONE = 10;

void stopMotor() {
  analogWrite(EN, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
}

float calculateSOC(float voltage) {
  // Simplified voltage-based estimate; not a calibrated fuel gauge.
  float soc = ((voltage - LOW_LIMIT) /
               (HIGH_LIMIT - LOW_LIMIT)) * 100.0;

  if (soc > 100.0) soc = 100.0;
  if (soc < 0.0) soc = 0.0;
  return soc;
}

void setup() {
  pinMode(EN, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  Serial.begin(9600);

  lcd.begin(16, 2);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("EV BMS SYSTEM");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  
  stopMotor();
  delay(1500);
  lcd.clear();

  Serial.println("EV BMS MOTOR CONTROL SIMULATION");
}

void loop() {
  // 1. Simulated battery pack voltage: 8.0V to 13.0V
  int batteryRaw = analogRead(BATTERY_POT);
  float batteryVoltage = 8.0 + (batteryRaw * 5.0 / 1023.0);

  // 2. Simulated current: 0A to 5A (manual potentiometer input)
  int currentRaw = analogRead(CURRENT_POT);
  float current = currentRaw * (5.0 / 1023.0);

  // 3. TMP36 temperature conversion
  int tempRaw = analogRead(TEMP_PIN);
  float tempVoltage = tempRaw * (5.0 / 1023.0);
  float temperature = (tempVoltage - 0.5) * 100.0;

  // 4. Approximate SOC from pack voltage
  float batterySOC = calculateSOC(batteryVoltage);

  // 5. Protection checks
  bool lowVoltage = batteryVoltage < LOW_LIMIT;
  bool highVoltage = batteryVoltage > HIGH_LIMIT;
  bool overCurrent = current > CURRENT_LIMIT;
  bool overTemperature = temperature > TEMP_LIMIT;

  bool fault = lowVoltage || highVoltage ||
               overCurrent || overTemperature;

  // 6. Motor control: permitted only when all simulated checks are safe
  int pwm = 0;

  if (fault) {
    stopMotor();
  } else {
    int potValue = analogRead(MOTOR_POT);

    if (potValue > CENTER + DEAD_ZONE) {
      // Pot turned right: clockwise (verify physical orientation)
      pwm = map(potValue, CENTER + DEAD_ZONE, 1023, 0, 255);
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
      analogWrite(EN, pwm);
    } else if (potValue < CENTER - DEAD_ZONE) {
      // Pot turned left: anticlockwise (verify physical orientation)
      pwm = map(potValue, 0, CENTER - DEAD_ZONE, 255, 0);
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
      analogWrite(EN, pwm);
    } else {
      stopMotor();
    }
  }

  // 7. 16x2 LCD: show fault first, otherwise live measurements
  lcd.setCursor(0, 0);
  if (fault) {
    lcd.print("BMS FAULT       ");
    lcd.setCursor(0, 1);

    if (lowVoltage) {
      lcd.print("LOW BATTERY     ");
    } else if (highVoltage) {
      lcd.print("OVER VOLTAGE    ");
    } else if (overCurrent) {
      lcd.print("OVER CURRENT    ");
    } else if (overTemperature) {
      lcd.print("HIGH TEMP       ");
    }
  } else {
    lcd.print("V:");
    lcd.print(batteryVoltage, 2);
    lcd.print(" SOC:");
    lcd.print((int)batterySOC);
    lcd.print("% ");

    lcd.setCursor(0, 1);
    lcd.print("I:");
    lcd.print(current, 2);
    lcd.print("A T:");
    lcd.print(temperature, 1);
    lcd.print("C ");
  }

  // 8. Serial Monitor telemetry
  Serial.println("------ EV BMS STATUS ------");
  Serial.print("Battery Voltage: ");
  Serial.print(batteryVoltage, 2);
  Serial.println(" V");

  Serial.print("Estimated SOC: ");
  Serial.print(batterySOC, 1);
  Serial.println(" %");

  Serial.print("Simulated Current: ");
  Serial.print(current, 2);
  Serial.println(" A");

  Serial.print("Temperature: ");
  Serial.print(temperature, 1);
  Serial.println(" C");

  Serial.print("Motor PWM: ");
  Serial.println(pwm);

  if (fault) {
    Serial.println("BMS FAULT - MOTOR STOPPED");
    if (lowVoltage) Serial.println("WARNING: LOW BATTERY");
    if (highVoltage) Serial.println("WARNING: OVERVOLTAGE");
    if (overCurrent) Serial.println("WARNING: OVERCURRENT");
    if (overTemperature) Serial.println("WARNING: HIGH TEMPERATURE");
  } else {
    Serial.println("BMS STATUS: NORMAL");
  }

  Serial.println("---------------------------");
  delay(500);
}
