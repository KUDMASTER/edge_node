#define LED_BUILTIN 2  // Replace 2 with the correct pin number for your board
void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.println("BOOT: ESP32 edge node alive");
}

void loop() {
  digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
  Serial.println("tick");
  delay(500);
}