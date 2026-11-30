#include <Adafruit_MPU6050.h>
#include <BleMouse.h>
#include <Wire.h>

constexpr int sdaPin = 23;
constexpr int sclPin = 22;
constexpr int redPin = 14;
constexpr int greenPin = 12;
constexpr int bluePin = 13;
constexpr unsigned long debounceMs = 25;
constexpr unsigned long sampleMs = 10;
constexpr float deadband = 0.08f;  // rad/s
constexpr float pixelsPerRadian = 420.0f;

class Button {
 public:
  explicit Button(int pin) : pin(pin) {}

  void begin() { pinMode(pin, INPUT_PULLUP); }
  bool isPressed() const { return pressed; }

  bool update(unsigned long now) {
    const bool reading = digitalRead(pin) == LOW;
    if (raw != reading) {
      raw = reading;
      changedAt = now;
    }
    if (pressed != raw && now - changedAt >= debounceMs) {
      pressed = raw;
      return true;
    }
    return false;
  }

 private:
  const int pin;
  bool raw = false;
  bool pressed = false;
  unsigned long changedAt = 0;
};

Button leftButton(21);
Button rightButton(19);
Button modeButton(18);
Adafruit_MPU6050 imu;
BleMouse mouse("ESP32 Air Mouse");
bool imuReady = false;
bool motionEnabled = true;
bool wasConnected = false;
float gyroBiasX = 0.0f;
float gyroBiasY = 0.0f;
float remainderX = 0.0f;
float remainderY = 0.0f;
unsigned long lastSample = 0;

void setLed(bool red, bool green, bool blue) {
  digitalWrite(redPin, red);
  digitalWrite(greenPin, green);
  digitalWrite(bluePin, blue);
}

bool calibrateGyro() {
  constexpr int samples = 150;
  float sumX = 0.0f;
  float sumY = 0.0f;
  sensors_event_t accel, gyro, temperature;
  for (int i = 0; i < samples; ++i) {
    if (!imu.getEvent(&accel, &gyro, &temperature)) {
      return false;
    }
    sumX += gyro.gyro.x;
    sumY += gyro.gyro.y;
    delay(sampleMs);
  }
  gyroBiasX = sumX / samples;
  gyroBiasY = sumY / samples;
  return true;
}

int mouseDelta(float rate, float seconds, float &remainder) {
  if (fabsf(rate) < deadband) {
    remainder = 0.0f;
    return 0;
  }
  const float movement = constrain(rate * seconds * pixelsPerRadian + remainder,
                                   -127.0f, 127.0f);
  const int wholePixels = static_cast<int>(movement);
  remainder = movement - wholePixels;
  return wholePixels;
}

void reportButton(bool pressed, uint8_t mask) {
  if (pressed) {
    mouse.press(mask);
  } else {
    mouse.release(mask);
  }
}

void setup() {
  Serial.begin(115200);
  leftButton.begin();
  rightButton.begin();
  modeButton.begin();
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  setLed(false, false, true);

  mouse.begin();
  Wire.begin(sdaPin, sclPin);
  if (imu.begin(0x68, &Wire)) {
    imu.setGyroRange(MPU6050_RANGE_250_DEG);
    imu.setFilterBandwidth(MPU6050_BAND_21_HZ);
    delay(100);
    Serial.println("Hold still while the gyro calibrates.");
    imuReady = calibrateGyro();
  }
  if (!imuReady) {
    Serial.println("MPU6050 unavailable. Mouse buttons remain enabled.");
  }
  lastSample = millis();
}

void loop() {
  const unsigned long now = millis();
  const bool leftChanged = leftButton.update(now);
  const bool rightChanged = rightButton.update(now);
  if (modeButton.update(now) && modeButton.isPressed()) {
    motionEnabled = !motionEnabled;
    remainderX = 0.0f;
    remainderY = 0.0f;
  }

  const bool connected = mouse.isConnected();
  if (connected) {
    if (leftChanged || !wasConnected) {
      reportButton(leftButton.isPressed(), MOUSE_LEFT);
    }
    if (rightChanged || !wasConnected) {
      reportButton(rightButton.isPressed(), MOUSE_RIGHT);
    }
  } else if (wasConnected) {
    mouse.release(MOUSE_LEFT | MOUSE_RIGHT);
    remainderX = 0.0f;
    remainderY = 0.0f;
  }
  wasConnected = connected;

  const unsigned long elapsed = now - lastSample;
  if (elapsed < sampleMs) {
    delay(1);
    return;
  }
  lastSample = now;
  setLed(!imuReady, imuReady && connected, imuReady && !connected);
  if (!connected || !imuReady || !motionEnabled) {
    return;
  }

  sensors_event_t accel, gyro, temperature;
  if (imu.getEvent(&accel, &gyro, &temperature)) {
    const float seconds = min(elapsed, 50UL) / 1000.0f;
    // Swap axes or invert their signs if the IMU is mounted differently.
    const int dx = mouseDelta(gyro.gyro.y - gyroBiasY, seconds, remainderX);
    const int dy = mouseDelta(gyro.gyro.x - gyroBiasX, seconds, remainderY);
    if (dx != 0 || dy != 0) {
      mouse.move(dx, dy);
    }
  }
}
