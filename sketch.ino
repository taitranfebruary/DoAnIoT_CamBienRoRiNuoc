const int sensorPin = 4;  // GPIO4
const int ledPin = 5;     // GPIO5

unsigned long lastDebounce = 0;
const unsigned long debounceDelay = 200;
int lastState = HIGH;
int currentState = HIGH; // KHỞI TẠO

void setup() {
  Serial.begin(115200);
  pinMode(sensorPin, INPUT_PULLUP); // pull-up nội bộ
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  // Khởi tạo trạng thái theo chân thực tế
  currentState = digitalRead(sensorPin);
  lastState = currentState;

  Serial.print("Init state: ");
  Serial.println(currentState == LOW ? "LOW (pressed)" : "HIGH (released)");
}

void loop() {
  int reading = digitalRead(sensorPin);

  if (reading != lastState) {
    lastDebounce = millis();
  }

  if ((millis() - lastDebounce) > debounceDelay) {
    if (reading != currentState) {
      currentState = reading;
      if (currentState == LOW) {
        Serial.println("💧 PHAT HIEN RO RI NUOC!");
        digitalWrite(ledPin, HIGH);
      } else {
        Serial.println("✅ KHONG CO RO RI.");
        digitalWrite(ledPin, LOW);
      }
    }
  }

  lastState = reading;
  delay(20);
}


