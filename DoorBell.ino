const byte BUTTON_PIN = 2;   
const byte LED_PIN = 8;
const byte BUZZER_PIN = 9;

const unsigned long DEBOUNCE_MS = 50;
const unsigned int NOTES[] = {659, 523};  
const unsigned int TIMES[] = {300, 500};   
const int NOTE_COUNT = 2;

int lastReading = HIGH;
int buttonState = HIGH;
int note = -1;                
unsigned long lastChange = 0;
unsigned long noteStart = 0;
unsigned long ringCount = 0;

void startNote(int i) {
  note = i;
  noteStart = millis();
  tone(BUZZER_PIN, NOTES[i]);
}

void updateMelody() {
  if (note < 0 || millis() - noteStart < TIMES[note]) return;

  if (note + 1 < NOTE_COUNT) {
    startNote(note + 1);
  } else {
    noTone(BUZZER_PIN);
    digitalWrite(LED_PIN, LOW);
    note = -1;
  }
}

void checkButton() {
  int reading = digitalRead(BUTTON_PIN);

  if (reading != lastReading) {
    lastReading = reading;
    lastChange = millis();
  }

  if (millis() - lastChange < DEBOUNCE_MS || reading == buttonState) return;
  buttonState = reading;

  if (buttonState == LOW && note < 0) {   
    ringCount++;
    Serial.print("Doorbell #");
    Serial.print(ringCount);
    Serial.println(" rung! Visitor at the door.");
    digitalWrite(LED_PIN, HIGH);
    startNote(0);
  }
}

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  Serial.begin(115200);
  Serial.println("Simulated Digital Doorbell Ready.");
}

void loop() {
  checkButton();
  updateMelody();
}