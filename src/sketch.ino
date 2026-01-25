#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <Servo.h>


#define DHTPIN 2
#define DHTTYPE DHT22
#define PIRPIN 3
#define BTNPIN 4
#define BUZZERPIN 7
#define LEDPIN 8
#define SERVOPIN 9
#define LDRPIN A0


DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2); 
Servo doorServo;


unsigned long doorOpenTime = 0;
bool isDoorOpen = false;
const unsigned long DOOR_DURATION = 3000; 

void setup() {

  pinMode(PIRPIN, INPUT);
  pinMode(BTNPIN, INPUT_PULLUP); 
  pinMode(BUZZERPIN, OUTPUT);
  pinMode(LEDPIN, OUTPUT);
  
 
  doorServo.attach(SERVOPIN);
  doorServo.write(0); 
  
  
  dht.begin();
  lcd.init();
  lcd.backlight();
  
  
  lcd.setCursor(0, 0);
  lcd.print("System Booting..");
  delay(2000); 
  lcd.clear();
}

void loop() {
 
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  int lightLevel = analogRead(LDRPIN);
  int motion = digitalRead(PIRPIN);
  int btnState = digitalRead(BTNPIN);


  lcd.setCursor(0, 0);
  if (isnan(temp)) { 
    lcd.print("Temp: Error     ");
  } else {
    lcd.print("Temp: ");
    lcd.print(temp, 1);
    lcd.print("C   ");
  }

  if (lightLevel > 500) { 
    digitalWrite(LEDPIN, HIGH);
  } else {
    digitalWrite(LEDPIN, LOW);  
  }

 
  if (motion == HIGH) {
    lcd.setCursor(0, 1);
    lcd.print("MOTION DETECTED!"); 
    tone(BUZZERPIN, 1000); 
  } else {
    noTone(BUZZERPIN); 
    lcd.setCursor(0, 1);
    
    
    if (isnan(hum)) {
      lcd.print("Hum: Error      "); 
    } else {
      lcd.print("Humidity: "); 
      lcd.print(hum, 1);
      lcd.print("% "); 
    }
  }

  
  if (btnState == LOW && !isDoorOpen) { 
    doorServo.write(90);       
    isDoorOpen = true;          
    doorOpenTime = millis();    
  }
  
  if (isDoorOpen && (millis() - doorOpenTime >= DOOR_DURATION)) {
    doorServo.write(0);         
    isDoorOpen = false;         
  }
  
 
  delay(100); 
}