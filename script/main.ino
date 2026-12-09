#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

#define LEFT_X_PIN A0
#define LEFT_Y_PIN A1
#define RIGHT_X_PIN A2
#define RIGHT_Y_PIN A3

#define B_CHANNEL 0
#define S_CHANNEL 4
#define E_CHANNEL 8
#define G_CHANNEL 12

#define MIN  102 
#define MAX  512 



const int maxSpeed = 120;
const int CENTER = 516;
const int ZONE = 15;

float bDegree = 90;
float sDegree = 90;
float eDegree = 90;
float gDegree = 90;

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);

bool check = false;
unsigned long lastTime = 0;

void writeServo(uint8_t channel, float angle) {
  angle = constrain(angle, 10, 170);
  uint16_t pulse;
  
  pulse = map((int)round(angle), 10, 170, MIN, MAX);
  
  pwm.setPWM(channel, 0, pulse);
}

void setup() {
  Serial.begin(115200);
  pwm.begin();
  pwm.setPWMFreq(50);
  delay(10);

  //writeServo(B_CHANNEL, 90); delay(1000);
  //writeServo(S_CHANNEL, 90); delay(1000);
  //writeServo(E_CHANNEL, 90); delay(1000);
  //writeServo(G_CHANNEL, 90);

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

    int rx = analogRead(RIGHT_X_PIN);
    int ry = analogRead(RIGHT_Y_PIN);

    bDegree = updateDegree(bDegree, lx, dt);
    sDegree = updateDegree(sDegree, ly, dt);
    eDegree = updateDegree(eDegree, rx, dt);
    gDegree = updateDegree(gDegree, ry, dt);

    //Serial.print(lx); Serial.print(", "); Serial.print(ly); 
    //Serial.print("||");
    //Serial.print(rx); Serial.print(", "); Serial.println(ry);

    writeServo(B_CHANNEL, bDegree);
    writeServo(S_CHANNEL, sDegree);
    writeServo(E_CHANNEL, eDegree);
    writeServo(G_CHANNEL, gDegree);
  }
}
