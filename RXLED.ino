// Libaries 
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <LiquidCrystal.h>

//// LCD CONNECTIONS
// RS  -> Pin 6
// E   -> Pin A0
// D4  -> Pin A1
// D5  -> Pin A2
// D6  -> Pin A3
// D7  -> Pin A4
LiquidCrystal lcd(6, A0, A1, A2, A3, A4);

// NRF24L01 CONNECTIONS
// CE   -> Pin 7
// CSN  -> Pin 8
// MOSI -> Pin 11
// MISO -> Pin 12
// SCK  -> Pin 13
// VCC  -> 3.3V
// GND  -> GND
RF24 radio(7, 8);

// This is the wireless address 
const byte address[6] = "00001";

// LED connection assosiaction 
const int redLED = 2;
const int blueLED = 3;
const int greenLED = 4;
const int buzzer = 5;

// Notification assosiaction 
int notification = 0;

void setup() {

  // Start up LCD
  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("System Ready");

// Start serial monitor 
  Serial.begin(115200);

// Start NRF240L1 Reciver 
  radio.begin();
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_LOW);
  radio.startListening();

  Serial.println("Receiver Ready");

  // Set LED and Buzzer as outputs 
  pinMode(redLED, OUTPUT);
  pinMode(blueLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  Serial.println("entering loop");
}

void loop() {

// check for wireless signal 
  if(radio.available()) {
    radio.read(&notification, sizeof(notification));

    Serial.print("Received: ");
    Serial.println(notification);

// Text Message 
    if (notification == 1) {
      digitalWrite(redLED, HIGH);
      digitalWrite(blueLED, LOW);
      digitalWrite(greenLED, LOW);

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("TEXT MESSAGE");

      lcd.setCursor(0, 1);
      lcd.print("Received");
      
      tone(buzzer, 1000);
      delay(1000);
      noTone(buzzer);
      delay(3000);
      lcd.clear();

      lcd.setCursor(0,0);
      lcd.print("System Ready");

      digitalWrite(redLED, LOW);

    }
    
    // Phone call 
    else if (notification == 2) {
      digitalWrite(redLED, LOW);
      digitalWrite(blueLED, HIGH);
      digitalWrite(greenLED, LOW);

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("PHONE CALL");

      lcd.setCursor(0, 1);
      lcd.print("Received");
      
      tone(buzzer, 1500);
      delay(1000);
      noTone(buzzer);
      delay(3000);
      lcd.clear();

      lcd.setCursor(0,0);
      lcd.print("System Ready");

      digitalWrite(blueLED, LOW);

    }

// Other Notification 
    else if (notification == 3) {
      digitalWrite(redLED, LOW);
      digitalWrite(blueLED, LOW);
      digitalWrite(greenLED, HIGH);

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("NOTIFICATION");

      lcd.setCursor(0, 1);
      lcd.print("Received");
      
      tone(buzzer, 2000);
      delay(1000);
      noTone(buzzer);
      delay(3000);
      lcd.clear();

      lcd.setCursor(0,0);
      lcd.print("System Ready");
      
      digitalWrite(greenLED, LOW);

    }

// Unkown notification 
    else {
      digitalWrite(redLED, LOW);
      digitalWrite(blueLED, LOW);
      digitalWrite(greenLED, LOW);

      noTone(buzzer);
    }
  }


}