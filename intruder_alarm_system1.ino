// C++ Code
const int TRIG_PIN = 6;
const int ECHO_PIN = 7;
const int BUZZER_PIN = 11;
const int DISTANCE_THRESHOLD = 18;

float duration_us;
float distance_cm;

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  // Trigger ultrasonic pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read echo time
  duration_us = pulseIn(ECHO_PIN, HIGH);

  // Convert time to distance
  distance_cm = 0.017 * duration_us;

  // Buzzer logic
  if (distance_cm < DISTANCE_THRESHOLD) {
    digitalWrite(BUZZER_PIN, HIGH);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }

  // Serial output
  Serial.print("Distance: ");
  Serial.print(distance_cm);
  Serial.println(" cm");

  delay(500);
}