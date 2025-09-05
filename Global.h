#include "esp_camera.h"


#define CAMERA_MODEL_WROVER_KIT
#include "camera_pins.h"

#define LEFT_MOTOR_PIN_1 27
#define LEFT_MOTOR_PIN_2 26
#define RIGHT_MOTOR_PIN_1 12
#define RIGHT_MOTOR_PIN_2 14
#define LED_PIN 2


// ------------- Fungsi untuk konversi warna dari RGB888 ke HSV -------------------
void rgb2hsv(uint8_t r, uint8_t g, uint8_t b, float &h, float &s, float &v) {
  float R = r / 255.0;
  float G = g / 255.0;
  float B = b / 255.0;

  float Cmax = max({ R, G, B });
  float Cmin = min({ R, G, B });
  float delta = Cmax - Cmin;

  // Hue calculation
  if (delta == 0) {
    h = 0;
  } else if (Cmax == R) {
    h = 60 * fmod(((G - B) / delta), 6);
  } else if (Cmax == G) {
    h = 60 * (((B - R) / delta) + 2);
  } else if (Cmax == B) {
    h = 60 * (((R - G) / delta) + 4);
  }
  if (h < 0) {
    h += 360;
  }

  // Saturation calculation
  if (Cmax == 0) {
    s = 0;
  } else {
    s = delta / Cmax;
  }

  // Value calculation
  v = Cmax;
}

// ------------- Fungsi Motion ------------------------------ //
void Motion(int speed, int turnspeed) {
  speed = constrain(speed, -255, 255);
  turnspeed = constrain(turnspeed, -255, 255);

  if (speed == 0) {
    // Berputar ketika kecepatan adalah 0
    if (turnspeed < 0) {  // Belok kanan
      analogWrite(LEFT_MOTOR_PIN_2, -turnspeed);
      analogWrite(RIGHT_MOTOR_PIN_2, 0);
      analogWrite(LEFT_MOTOR_PIN_1, 0);
      analogWrite(RIGHT_MOTOR_PIN_1, -turnspeed);
    } else {  // Belok kiri
      analogWrite(LEFT_MOTOR_PIN_2, 0);
      analogWrite(RIGHT_MOTOR_PIN_2, turnspeed);
      analogWrite(LEFT_MOTOR_PIN_1, turnspeed);
      analogWrite(RIGHT_MOTOR_PIN_1, 0);
    }
  } else {
    bool isMovingBackward = (speed < 0);
    int absoluteSpeed = abs(speed);

    int leftSpeed = absoluteSpeed + turnspeed;
    int rightSpeed = absoluteSpeed - turnspeed;

    leftSpeed = constrain(leftSpeed, -255, 255);
    rightSpeed = constrain(rightSpeed, -255, 255);

    if (isMovingBackward) {  // Mundur
      analogWrite(LEFT_MOTOR_PIN_2, leftSpeed);
      analogWrite(RIGHT_MOTOR_PIN_2, rightSpeed);
      analogWrite(LEFT_MOTOR_PIN_1, 0);
      analogWrite(RIGHT_MOTOR_PIN_1, 0);
    } else {  // Maju
      analogWrite(LEFT_MOTOR_PIN_2, 0);
      analogWrite(RIGHT_MOTOR_PIN_2, 0);
      analogWrite(LEFT_MOTOR_PIN_1, leftSpeed);
      analogWrite(RIGHT_MOTOR_PIN_1, rightSpeed);
    }
  }
}