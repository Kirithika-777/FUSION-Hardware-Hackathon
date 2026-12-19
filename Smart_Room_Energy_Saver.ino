#define PIR_PIN   27
#define FAN_PIN   26
#define LIGHT_PIN 13

#define RELAY_ON  LOW
#define RELAY_OFF HIGH

const unsigned long timeout = 10000;  // 10 seconds
unsigned long lastMotionTime = 0;
bool roomStatus = false;

void setRoom(bool on) {
  digitalWrite(FAN_PIN, on ? RELAY_ON : RELAY_OFF);
  digitalWrite(LIGHT_PIN, on ? HIGH : LOW);
  roomStatus = on;
  Serial.println(on ? "Motion: Fan + Light ON" : "No motion: Fan + Light OFF");
}

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  pinMode(FAN_PIN, OUTPUT);
  pinMode(LIGHT_PIN, OUTPUT);

  digitalWrite(FAN_PIN, RELAY_OFF);
  digitalWrite(LIGHT_PIN, LOW);

  Serial.println("Smart room energy saver started");
  Serial.println("Warming up PIR (60 s)...");
  delay(60000);
  Serial.println("Ready");
}

void loop() {
  int motion = digitalRead(PIR_PIN);
  Serial.print("PIR: ");
  Serial.println(motion);

  if (motion == HIGH) {
    lastMotionTime = millis();
    if (!roomStatus) setRoom(true);
  }

  if (roomStatus && millis() - lastMotionTime > timeout) {
    setRoom(false);
  }

  delay(300);
}
