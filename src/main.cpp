#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include <sensor_giroscopio.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
MPU6050Sensor gyro;

void setup() {
  Wire.begin(8 ,9);
  lcd.init();
  lcd.backlight();
  gyro.begin();
  lcd.setCursor(0 , 1);
}

void loop() {
  gyro.update();

  lcd.setCursor(0, 0);
  lcd.printf("X:%5.1f  Y:%5.1f", gyro.getAngleX(), gyro.getAngleY());

  lcd.setCursor(0, 1);
  lcd.printf("Z:%5.1f", gyro.getAngleZ());
}
