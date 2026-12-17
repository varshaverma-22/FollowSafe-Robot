// Autonomous Follow-Me Robot with Collision Warning
// Arduino UNO + HC-SR04 + 2 IR sensors + 2 L293D

// Sensor pins
const int LEFT_IR = A0;
const int ECHO = A1;
const int TRIG = A2;
const int RIGHT_IR = A3;

// Motor pins
const int L1 = 8, L2 = 9;
const int L3 = 10, L4 = 11;
const int R1 = 2, R2 = 3;
const int R3 = 4, R4 = 5;

// Output pins
const int PWM = 6;
const int BUZZER = 7;
const int RED = 12;
const int GREEN = 13;

// Distance limits (cm)
const int DANGER = 10;
const int MIN_DISTANCE = 20;
const int MAX_DISTANCE = 40;

// Measure distance using ultrasonic sensor
long getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 30000);

  if (duration == 0)
    return -1;

  return duration / 58;
}

// Control all four motors
// 1 = forward, -1 = reverse, 0 = stop
void drive(int left, int right, int speed) {

  digitalWrite(L1, left == 1);
  digitalWrite(L2, left == -1);
  digitalWrite(L3, left == 1);
  digitalWrite(L4, left == -1);

  digitalWrite(R1, right == 1);
  digitalWrite(R2, right == -1);
  digitalWrite(R3, right == 1);
  digitalWrite(R4, right == -1);

  analogWrite(PWM, speed);

  digitalWrite(GREEN, speed > 0);
  digitalWrite(RED, speed == 0);
}

void setup() {
  Serial.begin(9600);

  // Digital pins 2 to 13 are outputs
  for (int pin = 2; pin <= 13; pin++) {
    pinMode(pin, OUTPUT);
  }

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(LEFT_IR, INPUT);
  pinMode(RIGHT_IR, INPUT);

  drive(0, 0, 0);
}

void loop() {

  long distance = getDistance();

  int left = digitalRead(LEFT_IR);
  int right = digitalRead(RIGHT_IR);

  int speed = 0;
  const char* action = "STOP";

  // 1. Invalid sensor reading
  if (distance < 0) {
    drive(0, 0, 0);
    action = "NO ECHO";
  }

  // 2. Collision warning
  else if (distance < DANGER) {
    drive(0, 0, 0);
    action = "EMERGENCY STOP";
  }

  // 3. Maintain safe distance
  else if (distance < MIN_DISTANCE) {
    drive(0, 0, 0);
    action = "WAIT";
  }

  // 4. Target outside following range
  else if (distance > MAX_DISTANCE) {
    drive(0, 0, 0);
    action = "OUT OF RANGE";
  }

  // 5. Target on left
  else if (left == LOW && right == HIGH) {
    speed = 180;
    drive(-1, 1, speed);
    action = "TURN LEFT";
  }

  // 6. Target on right
  else if (left == HIGH && right == LOW) {
    speed = 180;
    drive(1, -1, speed);
    action = "TURN RIGHT";
  }

  // 7. Follow target straight ahead
  else {
    speed = map(distance, 20, 40, 120, 220);
    drive(1, 1, speed);
    action = "FORWARD";
  }

  // Audible collision warning
  if (distance >= 0 && distance < DANGER)
    tone(BUZZER, 1000);
  else
    noTone(BUZZER);

  // UART monitoring
  Serial.print("D: ");
  Serial.print(distance);
  Serial.print(" cm | L: ");
  Serial.print(left);
  Serial.print(" | R: ");
  Serial.print(right);
  Serial.print(" | PWM: ");
  Serial.print(speed);
  Serial.print(" | ");
  Serial.println(action);

  delay(100);
}
