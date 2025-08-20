#include "Adafruit_MPU6050.h"
#include <Adafruit_Sensor.h>
#include "RTClib.h"
#include <Wire.h>

TwoWire I2CMPU = TwoWire(1);
Adafruit_MPU6050 mpu;
RTC_DS1307 rtc;

void scanBus(TwoWire &bus, int sda, int scl, const char *name) {
  bus.begin(sda, scl);
  Serial.print("\nScanning "); Serial.print(name);
  Serial.print(" (SDA="); Serial.print(sda);
  Serial.print(", SCL="); Serial.print(scl); Serial.println(")");

  byte error, address;
  int nDevices = 0;

  for (address = 1; address < 127; address++) {
    bus.beginTransmission(address);
    error = bus.endTransmission();

    if (error == 0) {
      Serial.print("I2C device found at 0x");
      if (address < 16) Serial.print("0");
      Serial.print(address, HEX);
      Serial.println(" !");
      nDevices++;
    }
  }

  if (nDevices == 0) Serial.println("No I2C devices found\n");
  else Serial.println("done\n");
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("I2C Scanner Dual Bus");

  // Scan RTC di 21/22
  scanBus(Wire, 21, 22, "RTC Bus");

  // Scan MPU di 25/26
  scanBus(I2CMPU, 25, 26, "MPU Bus");

  Serial.println("Uji MPU6050 + RTC");

  if (!mpu.begin(0x69, &I2CMPU)) {   // ganti ke 0x68 kalau hasil scan = 0x68
    Serial.println("MPU6050 gagal!");
    while (1) yield();
  }
  Serial.println("MPU6050 OK");

  if (!rtc.begin()) {
    Serial.println("RTC tidak terdeteksi!");
    while (1);
  }

  if (!rtc.isrunning()) {
    Serial.println("RTC belum diset, set otomatis dari waktu compile!");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
}

void loop() {
  DateTime now = rtc.now();
  Serial.print("Waktu RTC: ");
  Serial.print(now.hour()); Serial.print(":");
  Serial.print(now.minute()); Serial.print(":");
  Serial.print(now.second()); Serial.print(" ");
  Serial.print(now.day()); Serial.print("/");
  Serial.print(now.month()); Serial.print("/");
  Serial.println(now.year());

  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  Serial.print("Akselerometer ");
  Serial.print("X: "); Serial.print(a.acceleration.x, 1);
  Serial.print(" Y: "); Serial.print(a.acceleration.y, 1);
  Serial.print(" Z: "); Serial.print(a.acceleration.z, 1);
  Serial.println(" m/s^2");

  Serial.print("Giroskop ");
  Serial.print("X: "); Serial.print(g.gyro.x, 1);
  Serial.print(" Y: "); Serial.print(g.gyro.y, 1);
  Serial.print(" Z: "); Serial.print(g.gyro.z, 1);
  Serial.println(" rad/s");

  delay(1000);
}
