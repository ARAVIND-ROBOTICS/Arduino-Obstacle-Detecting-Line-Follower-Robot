
/*
  3 SENSOR LINE FOLLOWING ROBOT
  + ULTRASONIC OBSTACLE DETECTION

  Arduino Uno
  3 x TCRT5000
  HC-SR04
  L298N Motor Driver
*/

// TCRT5000 SENSOR PINS
#define LEFT_SENSOR A0
#define CENTER_SENSOR A1
#define RIGHT_SENSOR A2

// ULTRASONIC SENSOR PINS
#define TRIG_PIN 11
#define ECHO_PIN 12

// L298N MOTOR DRIVER PINS
#define ENA 5
#define IN1 7
#define IN2 8
#define IN3 9
#define IN4 10
#define ENB 6

// BLACK DETECTION
#define BLACK_STATE HIGH

// MOTOR SPEED SETTINGS
const int MOTOR_SPEED = 150;
const int TURN_SPEED = 170;

// OBSTACLE DISTANCE
const int OBSTACLE_DISTANCE = 20;

void setup() {

  Serial.begin(9600);

  pinMode(LEFT_SENSOR, INPUT);
  pinMode(CENTER_SENSOR, INPUT);
  pinMode(RIGHT_SENSOR, INPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopCar();
}

// ULTRASONIC DISTANCE
long getDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2;
}

// MOVE FORWARD
void forward() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
}

// TURN LEFT
void turnLeft() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, TURN_SPEED);
  analogWrite(ENB, TURN_SPEED);
}

// TURN RIGHT
void turnRight() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, TURN_SPEED);
  analogWrite(ENB, TURN_SPEED);
}

// STOP MOTORS
void stopCar() {

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// MAIN PROGRAM
void loop() {

  // CHECK OBSTACLE
  long distance = getDistance();

  Serial.print("Distance: ");
  Serial.println(distance);

  if (distance == -1 || distance <= OBSTACLE_DISTANCE) {
    stopCar();
    return;
  }

  // READ THREE SENSORS
  bool L = (digitalRead(LEFT_SENSOR) == BLACK_STATE);
  bool C = (digitalRead(CENTER_SENSOR) == BLACK_STATE);
  bool R = (digitalRead(RIGHT_SENSOR) == BLACK_STATE);

  Serial.print("LEFT: ");
  Serial.print(L);
  Serial.print(" CENTER: ");
  Serial.print(C);
  Serial.print(" RIGHT: ");
  Serial.println(R);

  // LINE FOLLOWING LOGIC

  if (!L && C && !R) {
    forward();
  }

  else if (L && !R) {
    turnLeft();
  }

  else if (R && !L) {
    turnRight();
  }

  else if (L && C && R) {
    forward();
  }

  else if (!L && !C && !R) {
    stopCar();
  }

  else {
    forward();
  }

  delay(10);
}
