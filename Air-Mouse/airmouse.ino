#include <Wire.h>
#include <MPU6050.h>

MPU6050 mpu;

/* Button pins */
#define BTN_LEFT   21
#define BTN_RIGHT  19
#define BTN_MODE   18

/* RGB LED pins */
#define LED_R 14
#define LED_G 12
#define LED_B 13

void setRGB(bool r, bool g, bool b) {
  digitalWrite(LED_R, r);
  digitalWrite(LED_G, g);
  digitalWrite(LED_B, b);
}

void setup() {
  Serial.begin(115200);

  /* I2C */
  Wire.begin(23, 22);   // SDA, SCL

  /* MPU6050 */
  if (!mpu.begin()) {
    Serial.println("MPU6050 not detected");
    while (1);
  }

  /* Buttons (active LOW) */
  pinMode(BTN_LEFT, INPUT_PULLUP);
  pinMode(BTN_RIGHT, INPUT_PULLUP);
  pinMode(BTN_MODE, INPUT_PULLUP);

  /* RGB LED */
  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);

  setRGB(0, 0, 0);
}

void loop() {
  bool left  = !digitalRead(BTN_LEFT);
  bool right = !digitalRead(BTN_RIGHT);
  bool mode  = !digitalRead(BTN_MODE);

  if (left) {
    setRGB(1, 0, 0);     // RED
    Serial.println("LEFT");
  }
  else if (right) {
    setRGB(0, 0, 1);     // BLUE
    Serial.println("RIGHT");
  }
  else if (mode) {
    setRGB(0, 1, 0);     // GREEN
    Serial.println("MODE");
  }
  else {
    setRGB(0, 0, 0);
  }

  delay(50);
}