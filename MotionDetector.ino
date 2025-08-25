const int motionPin = 2;     // Motion sensor OUT
const int buttonPin = 4;     // Button OUT
const int ledPin = 3;        // Breadboard LED

bool ledState = false;
bool motionTriggered = false;

void setup() {
  Serial.begin(9600);
  pinMode(motionPin, INPUT);
  pinMode(buttonPin, INPUT);
  pinMode(ledPin, OUTPUT);

  attachInterrupt(digitalPinToInterrupt(motionPin), motionISR, RISING);
}

void loop() {
  // Button handling (polling style)
  if (digitalRead(buttonPin) == LOW) {
    ledState = !ledState;
    digitalWrite(ledPin, ledState ? HIGH : LOW);
    Serial.print("Button pressed! LED is now ");
    Serial.println(ledState ? "ON" : "OFF");
    delay(500);  // Debounce
  }

  // Motion sensor interrupt flag check
  if (motionTriggered) {
    Serial.println("Motion detected! LED ON");
    digitalWrite(ledPin, HIGH);
    delay(1000);
    digitalWrite(ledPin, ledState ? HIGH : LOW);  // Return to previous state
    Serial.println("Motion event finished.");
    motionTriggered = false;
  }
}

void motionISR() {
  motionTriggered = true;
}
