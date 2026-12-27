
#include <AFMotor.h>
#include <Servo.h>

// Motor Shield V1
AF_DCMotor motor1(1);
AF_DCMotor motor2(2);
AF_DCMotor motor3(3);
AF_DCMotor motor4(4);

// Ultrasonic sensor
#define TRIG A0
#define ECHO A1

// Servo motor
Servo scanner;
#define SERVO_PIN 10

int distance;
int leftDistance;
int rightDistance;

void setup() {
  Serial.begin(9600);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  scanner.attach(SERVO_PIN);
  scanner.write(90);

  // Motor speed
  motor1.setSpeed(180);
  motor2.setSpeed(180);
  motor3.setSpeed(180);
  motor4.setSpeed(180);

  stopRobot();
  delay(1000);
}

void loop() {
  scanner.write(90);
  delay(200);

  distance = getDistance();

  Serial.println(distance);

  if (distance > 25) {
    forward();
  }
  else {
    stopRobot();
    delay(300);

    backward();
    delay(350);

    stopRobot();
    delay(300);

    // Scan left
    scanner.write(150);
    delay(500);
    leftDistance = getDistance();

    // Scan right
    scanner.write(30);
    delay(500);
    rightDistance = getDistance();

    scanner.write(90);
    delay(300);

    // Choose direction
    if (leftDistance > rightDistance) {
      turnLeft();
      delay(500);
    }
    else {
      turnRight();
      delay(500);
    }

    stopRobot();
    delay(200);
  }
}

// Distance measurement
int getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 30000);

  if (duration == 0) return 0;

  return duration * 0.034 / 2;
}

// Movement functions
void forward() {
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}

void backward() {
  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
}

void turnLeft() {
  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}

void turnRight() {
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
}

void stopRobot() {
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
}
