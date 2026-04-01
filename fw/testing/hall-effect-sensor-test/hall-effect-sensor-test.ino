const int HALL_SENSE_PIN = A7;


void setup() {
  Serial.begin(115200);
  Serial.println("\n\n Hall Effect Test");
}

void loop() {
  Serial.println(analogRead(HALL_SENSE_PIN));
  delay(500);
}
