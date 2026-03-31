#include <Stepper.h>

// Stepper motor setup
const int stepsPerRevolution = 2048;       // for 28BYJ-48 stepper motor
Stepper myStepper(stepsPerRevolution, 8, 9, 10, 11);
int stepsFor90 = stepsPerRevolution / ;   // 90-degree turn

// LED pins
const int redLED = 5;
const int yellowLED = 6;
const int greenLED = 7;

// Ultrasonic sensor pins
const int trigPin = 4;
const int echoPin = 3;

void setup() {
  myStepper.setSpeed(8); // slower = more accurate

  // LED setup
  pinMode(redLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(greenLED, OUTPUT);

  // Idle state
  myStepper.step(0);             // Barrier down
  digitalWrite(redLED, HIGH);    // Red ON
  digitalWrite(yellowLED, LOW);  // Yellow OFF
  digitalWrite(greenLED, LOW);   // Green OFF
}

long readUltrasonicDistance(int triggerPin, int echoPin) {
  pinMode(triggerPin, OUTPUT);
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(2);

  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(triggerPin, LOW);

  pinMode(echoPin, INPUT);
  return pulseIn(echoPin, HIGH);
}

void loop() {
  // Read distance in cm
  int distance = 0.01723 * readUltrasonicDistance(trigPin, echoPin);

  if (distance < 7) {
    // Motion detected → turn off red, turn on yellow
    digitalWrite(redLED, LOW);
    digitalWrite(yellowLED, HIGH);
    digitalWrite(greenLED, LOW);
    delay(3000); // Yellow ON for 3 seconds

    // Open barrier → yellow OFF, green ON
    myStepper.step(stepsFor90);
    digitalWrite(yellowLED, LOW);
    digitalWrite(greenLED, HIGH);
    delay(6000); // Barrier stays open for 6 seconds

    // Close barrier → green OFF, red back ON
    myStepper.step(-stepsFor90);
    digitalWrite(greenLED, LOW);
    digitalWrite(redLED, HIGH);   // Back to idle red
  }

  delay(200); // Small delay to stabilize sensor reading
}