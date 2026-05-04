#include <SoftwareSerial.h>
#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define IR_PIN 2
#define FAN_PIN 9
#define DHTPIN 4
#define DHTTYPE DHT11

SoftwareSerial esp(8, 7);   // RX, TX
DHT dht(DHTPIN, DHTTYPE);

// Try 0x27, if not working use 0x3F
LiquidCrystal_I2C lcd(0x27, 16, 2);

int currentSpeed = 0;
bool manualMode = false;

void setup() {
  pinMode(IR_PIN, INPUT_PULLUP);   
  pinMode(FAN_PIN, OUTPUT);

  Serial.begin(9600);
  esp.begin(9600);

  dht.begin();

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print("Starting...");
  delay(1000);
}

void loop() {

  
  int count = 0;
  for (int i = 0; i < 5; i++) {
    if (digitalRead(IR_PIN) == HIGH) count++;
    delay(5);
  }
  int person = (count >= 3) ? HIGH : LOW;

  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  if (isnan(temp)) temp = 0;
  if (isnan(hum)) hum = 0;


  if (esp.available()) {
    String cmd = esp.readStringUntil('\n');
    cmd.trim();

    if (cmd == "ON") {
      manualMode = true;
      currentSpeed = 255;
    }
    else if (cmd == "OFF") {
      manualMode = true;
      currentSpeed = 0;
    }
    else if (cmd == "AUTO") {
      manualMode = false;
    }
  }

  int target = currentSpeed;

 
  if (!manualMode) {
    if (person == LOW) {   
      if (temp < 28) target = 0;
      else if (temp < 32) target = 200;
      else target = 255;
    } else {
      target = 0;
    }
  }

  if (currentSpeed < target) currentSpeed += 10;
  else if (currentSpeed > target) currentSpeed -= 10;

  analogWrite(FAN_PIN, currentSpeed);


  String data = "Temp:" + String(temp) +
                ",Hum:" + String(hum) +
                ",Person:" + String(person == HIGH ? 1 : 0) +
                ",Speed:" + String(currentSpeed);

  esp.println(data);
  Serial.println(data);

  
  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print("T:");
  lcd.print(temp);
  lcd.print(" H:");
  lcd.print(hum);

  lcd.setCursor(0,1);
  lcd.print(manualMode ? "MAN " : "AUTO ");
  lcd.print(person == LOW ? "P " : "E ");
  lcd.print("S:");
  lcd.print(currentSpeed);

  delay(200);
}
