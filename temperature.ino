#include "matrix.h"

int v = 0;  // LED表示用

const int analogPin = 0;      // アナログピン
const float B = 3435.0;       // B定数
const float R0 = 10000.0;     // 25℃ゼロ負荷抵抗値
const float Rd = 9900.0;      // 接続抵抗
const float Tk = 273.15;      // 絶対温度
const float T0 = 25.0 + Tk;   // 基準温度
void setup() {
  Serial.begin(9600);
  initLEDMatrix();
}

void loop() {
  float value = analogRead(analogPin);
  // 温度によって変化する抵抗
  float Rt = Rd * value / (1023 - value);
  // 抵抗の変化量による温度[K]
  float T = 1 / ((1/B) * log(Rt / R0) + (1 / T0));
  // 摂氏に変換
  float Td = T - Tk;
  Serial.print("温度：");
  Serial.println(Td);
  // LED表示
  updateDisplay(int(round(Td*10)));
  delay(500);
}
