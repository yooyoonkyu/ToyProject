#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>

Adafruit_BNO055 bno = Adafruit_BNO055(55);

void setup() {
Serial.begin(115200);
while (!Serial);

if (!bno.begin()) {
Serial.println("No BNO055 detected... Check wiring!");
while (1);
}

delay(1000);
bno.setExtCrystalUse(true);
}

void loop() {
// 쿼터니언 읽기
imu::Quaternion quat = bno.getQuat();

float w = quat.w();
float x = quat.x();
float y = quat.y();
float z = quat.z();

float ysqr = y * y;

float t0 = +2.0f * (w * x + y * z);
float t1 = +1.0f - 2.0f * (x * x + ysqr);
float roll = atan2(t0, t1);

float t2 = +2.0f * (w * y - z * x);
t2 = t2 > 1.0f ? 1.0f : t2;
t2 = t2 < -1.0f ? -1.0f : t2;
float pitch = asin(t2);

float t3 = +2.0f * (w * z + x * y);
float t4 = +1.0f - 2.0f * (ysqr + z * z);
float yaw = atan2(t3, t4);

roll = roll * 180.0f / PI;
pitch = pitch * 180.0f / PI;
yaw = yaw * 180.0f / PI;

// ----- Serial Plotter용 출력 -----
Serial.print(roll);
Serial.print(",");
Serial.print(pitch);
Serial.print(",");
Serial.print(yaw);
Serial.print(",");
Serial.print(180); // Y축 상한
Serial.print(",");
Serial.println(-180); // Y축 하한

delay(20);
}