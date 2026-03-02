#include <LiquidCrystal_I2C.h>
#include <string.h>

#define Motor A0
#define FeederIR A2
#define CaptureIR 7
#define LED 4
#define KEYPAD A3


byte loadedFeedderChar[] = {
  B00100,
  B00100,
  B00100,
  B00100,
  B10101,
  B01110,
  B00100,
};
byte startChar[] = {
  B00000,
  B11011,
  B11011,
  B11011,
  B11011,
  B11011,
  B00000
};
byte stopChar[] = {
  B00000,
  B00100,
  B01110,
  B11111,
  B01110,
  B00100,
  B00000
};
byte historyChar[] = {
  B00000,
  B01010,
  B01010,
  B01110,
  B01010,
  B01010,
  B00000
};
byte camReady[] = {
  B00000,
  B10010,
  B10110,
  B11110,
  B10110,
  B10010,
  B00000,
};

LiquidCrystal_I2C lcd(0x27, 20, 4);

byte h1 = 0;
byte h2 = 0;
byte h5 = 0;
byte t1 = 0;
int total = 0;

void setup() {
  Serial.begin(115200);
  pinMode(Motor, OUTPUT);
  pinMode(FeederIR, INPUT);
  pinMode(CaptureIR, INPUT);
  pinMode(KEYPAD, INPUT);
  pinMode(LED, OUTPUT);

  digitalWrite(Motor, LOW);

  lcd.init();
  lcd.backlight();
  lcd.createChar(0, loadedFeedderChar);
  lcd.createChar(1, startChar);
  lcd.createChar(2, stopChar);
  lcd.createChar(3, historyChar);
  lcd.createChar(4, camReady);

  lcd.setCursor(0, 0);
  lcd.print(" Currency Counting");

  lcd.setCursor(0, 1);
  lcd.print("      Machine");

  lcd.setCursor(0, 2);
  lcd.print("      By SEUN");

  lcd.setCursor(0, 3);
  lcd.print("   COS/5588/2019");

  while (1) {
    if (Serial.available() && Serial.read() == 'K') {
      lcd.setCursor(18, 0);
      lcd.write(byte(4));
      break;
    }
  }
  delay(750);

  display();
}
void display() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("N100: ");
  lcd.setCursor(6, 0);
  lcd.print(h1);

  lcd.setCursor(0, 1);
  lcd.print("N200: ");
  lcd.setCursor(6, 1);
  lcd.print(h2);

  lcd.setCursor(0, 2);
  lcd.print("N500: ");
  lcd.setCursor(6, 2);
  lcd.print(h5);

  lcd.setCursor(10, 2);
  lcd.print("N1000: ");
  lcd.setCursor(18, 2);
  lcd.print(t1);

  lcd.setCursor(0, 3);
  lcd.print("Total: N");
  lcd.setCursor(8, 2);
  lcd.print(total);
}
void captureImage() {
  Serial.write('C');
  delay(150);
  if (Serial.available()) {
    String str = Serial.readString();

    if (str.equals("100_f") || str.equals("100_b")) h1++;
    else if (str.equals("200_f_n") || str.equals("200_b_n")) h2++;
    else if (str.equals("500_f_n") || str.equals("500_b_n")) h5++;
    else if (str.equals("1000_f_n") || str.equals("1000_b_n")) t1++;
  } else {
    delay(50);
    captureImage();
  }
}
void start() {
  h1 = 0;
  h2 = 0;
  h5 = 0;
  t1 = 0;
  total = 0;
  display();
  digitalWrite(Motor, HIGH);
  while (1) {
    if (digitalRead(CaptureIR) == LOW) {
      delay(50);
      captureImage();
      display();
    } else if (digitalRead(CaptureIR) && digitalRead(FeederIR)) {
      stop();
      return;
    }
    delay(50);
  }
}
void stop() {
  digitalWrite(Motor, LOW);
  total = (h1 * 100) + (h2 * 200) + (h5 * 500) + (t1 * 1000);
  display();
}
void keyPad(int value) {
  if (value >= 1000) {
    if (digitalRead(FeederIR) == LOW) {
      lcd.setCursor(19, 1);
      lcd.write(byte(1));
      delay(150);
      lcd.setCursor(19, 1);
      lcd.print(" ");
      start();
    }
  } else if (value >= 640) {
    lcd.setCursor(19, 1);
    lcd.write(byte(2));
    delay(150);
    lcd.setCursor(19, 1);
    lcd.print(" ");

  } else if (value >= 480) {
    lcd.setCursor(19, 1);
    lcd.write(byte(3));
    delay(150);
    lcd.setCursor(19, 1);
    lcd.print(" ");
  }
}
void loop() {

  keyPad(analogRead(KEYPAD));

  if (digitalRead(FeederIR) == LOW) {
    lcd.setCursor(19, 0);
    lcd.write(byte(0));
  } else {
    lcd.setCursor(19, 0);
    lcd.print(" ");
  }

  delay(200);
}