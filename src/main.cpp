#include <Wire.h>
#include <Adafruit_VL53L0X.h>

Adafruit_VL53L0X lox = Adafruit_VL53L0X();

void setup() {
  Serial.begin(115200);
  delay(400);               // даём время открыть Serial Monitor
  Serial.println("\n=== VL53L0X на ESP32-S3 (SDA=4, SCL=5) ===");
  Serial.println("Начинаем инициализацию...\n");

  // Явно указываем пины I2C
  Wire.begin(4, 5);         // SDA = GPIO4,   SCL = GPIO5

  if (!lox.begin()) {
    Serial.println("ОШИБКА: VL53L0X не найден!");
    Serial.println("Проверьте подключение:");
    Serial.println("  VL53L0X SDA   → плата GPIO4");
    Serial.println("  VL53L0X SCL   → плата GPIO5");
    Serial.println("  VL53L0X VCC   → 3V3");
    Serial.println("  VL53L0X GND   → GND");
    Serial.println("  XSHUT и GPIO1 можно не подключать");
    Serial.println("\nПрограмма остановлена.");
    while (true) {
      delay(500);
      Serial.print(".");
    }
  }

  Serial.println("VL53L0X успешно инициализирован ✓");
  Serial.println("Диапазон измерений ≈ 30 – 2000 мм");
  Serial.println("-----------------------------------\n");
}

void loop() {
  VL53L0X_RangingMeasurementData_t measure;
  
  lox.rangingTest(&measure, false);     // false = без отладочного вывода

  Serial.print("Расстояние: ");

  if (measure.RangeStatus != 4) {       // 4 = ошибка / вне диапазона
    Serial.print(measure.RangeMilliMeter);
    Serial.print(" мм");

    if (measure.RangeMilliMeter < 80) {
      Serial.print("  ← очень близко");
    } else if (measure.RangeMilliMeter > 1800) {
      Serial.print("  ← далеко");
    }
  } else {
    Serial.print("вне диапазона");
  }

  Serial.println();

  delay(250);   // ~4 измерения в секунду — комфортно и не перегружает
}