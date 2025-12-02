const int latchPin = 10;
const int clockPin = 11;
const int dataPin  = 12;
const int oePin    = 3;
const int tempPin = A0;
const int potPin = A2;
const int relayPin = 7;
const int lrdPin = A1;

int datArray[16] = {
  B11111100, B01100000, B11011010, B11110010,
  B01100110, B10110110, B10111110, B11100000,
  B11111110, B11110110, B11101110, B00111110,
  B10011100, B01111010, B10011110, B10001110
};

volatile bool tickFlag = false;
int currentNum = 0;

void setup() {
  pinMode(latchPin, OUTPUT);
  pinMode(clockPin, OUTPUT);
  pinMode(dataPin, OUTPUT);
  pinMode(oePin, OUTPUT);
  analogWrite(oePin, 0);
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, LOW);

  Serial.begin(9600);   // 9600 bits per second is standard

  // --- Timer1 setup for 1Hz interrupt ---
  cli();                 // stop interrupts
  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1  = 0;
  OCR1A  = 15624;        // (16MHz / 1024) - 1 = 1Hz
  TCCR1B |= (1 << WGM12);              // CTC mode
  TCCR1B |= (1 << CS12) | (1 << CS10); // 1024 prescaler
  TIMSK1 |= (1 << OCIE1A);             // enable compare interrupt
  sei();                 // allow interrupts
}

void loop() {
  float tempC = (analogRead(tempPin) / 1023.0) * 500;
  int threshold = map(analogRead(potPin), 0, 1023, 15, 35);

  if (tempC >= threshold)
    digitalWrite(relayPin, HIGH);
  else
    digitalWrite(relayPin, LOW);

  if (tickFlag) {
    tickFlag = false;

    displayHex(currentNum);

    currentNum++;
    if (currentNum >= 16) currentNum = 0;
  }

  int ldrValue = analogRead(lrdPin);

  int pwmValue = map(ldrValue, 0, 1000, 255, 0);

  pwmValue = constrain(pwmValue, 0, 255);

  analogWrite(oePin, 0);

  Serial.print("Temp: ");
  Serial.print(tempC);
  Serial.print("  Thresh: ");
  Serial.print(threshold);
  Serial.print("  LDR: ");
  Serial.print(ldrValue);
  Serial.print("  PWM: ");
  Serial.println(pwmValue);
}

void displayHex(int n) {
  digitalWrite(latchPin, LOW);
  shiftOut(dataPin, clockPin, MSBFIRST, datArray[n]);
  digitalWrite(latchPin, HIGH);
}

ISR(TIMER1_COMPA_vect) {
  tickFlag = true;
}
