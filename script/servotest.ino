#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

#define LEFT_X_PIN A2
#define LEFT_Y_PIN A3

#define SERVO_CHANNEL 0
#define SERVOMIN  102   
#define SERVOMAX  512   

const int maxSpeed = 120;
const int CENTER = 516;
const int ZONE = 20;

float Degree = 90.0;
float Angle = 90.0;

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);

bool check = false;
unsigned long lastTime = 0;

void writeServo(uint8_t channel, float angle) {
  angle = constrain(angle, 10, 170);
  uint16_t pulse = map((int)round(angle), 10, 170, SERVOMIN, SERVOMAX);
  pwm.setPWM(channel, 0, pulse);
}

void setup() {
  Serial.begin(115200);

  pwm.begin();
  pwm.setPWMFreq(50);
  delay(10);

  writeServo(SERVO_CHANNEL, 90);
  lastTime = millis();
  Serial.println("Start");
}

float joystickSpeed(int value) {
  int offset = value - CENTER;
  if (abs(offset) < ZONE) return 0;

  float speed = float(offset) / (512 - ZONE);

  return constrain(speed, -1, 1);
}

float updateDegree(float angle, int input, float dt) {
  float speed = joystickSpeed(input) * maxSpeed;
  angle += speed * dt;

  return constrain(angle, 10, 170);
}

void loop() {
  while (Serial.available()) {
    char cmd = Serial.read();

    if (cmd == 's') {
      check = true;
      lastTime = millis();
    }

    if (cmd == 'p') {
      check = false;
    }
  }

  unsigned long now = millis();

  if (check && now - lastTime >= 20) {
    float dt = (now - lastTime) / 1000.0;
    lastTime = now;

    int lx = analogRead(LEFT_X_PIN);
    int ly = analogRead(LEFT_Y_PIN);

    Degree = updateDegree(Degree, lx, dt);
    writeServo(SERVO_CHANNEL, Degree);
  }
}
