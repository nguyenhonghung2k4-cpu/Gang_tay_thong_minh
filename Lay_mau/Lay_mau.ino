#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>

// --- Định nghĩa chân cảm biến Hall ---
#define HALL_PIN_1 32 
#define HALL_PIN_2 33 
#define HALL_PIN_3 14 
#define HALL_PIN_4 13 

Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(12345);

void setup() {
  Serial.begin(115200);

  // Kích hoạt điện trở kéo lên bên trong ESP32
  // Mặc định các chân này sẽ ở mức CAO (HIGH) khi không có nam châm
  pinMode(HALL_PIN_1, INPUT_PULLUP);
  pinMode(HALL_PIN_2, INPUT_PULLUP);
  pinMode(HALL_PIN_3, INPUT_PULLUP);
  pinMode(HALL_PIN_4, INPUT_PULLUP);

  if (!accel.begin()) {
    Serial.println("Loi: Khong tim thay ADXL345!");
    while (1);
  }
  
  accel.setDataRate(ADXL345_DATARATE_100_HZ);
  Serial.println();
  
  // IN HÀNG TIÊU ĐỀ
  Serial.println("x,y,z,h1,h2,h3,h4");
}

void loop() {
  sensors_event_t event; 
  accel.getEvent(&event);

  // ==========================================================
  // XỬ LÝ LOGIC CẢM BIẾN HALL RÕ RÀNG
  // Nguyên lý A3144: Khi có cực Nam chạm vào -> Trả về mức LOW.
  // Nếu LOW -> Gán h = 1 (Có chạm).
  // Nếu HIGH -> Gán h = 0 (Không chạm, tự reset về mặc định).
  // ==========================================================
  
  int h1 = (digitalRead(HALL_PIN_1) == LOW) ? 1 : 0;
  int h2 = (digitalRead(HALL_PIN_2) == LOW) ? 1 : 0;
  int h3 = (digitalRead(HALL_PIN_3) == LOW) ? 1 : 0;
  int h4 = (digitalRead(HALL_PIN_4) == LOW) ? 1 : 0;

  // In dữ liệu ra định dạng CSV
  Serial.print(event.acceleration.x); Serial.print(",");
  Serial.print(event.acceleration.y); Serial.print(",");
  Serial.print(event.acceleration.z); Serial.print(",");
  Serial.print(h1); Serial.print(",");
  Serial.print(h2); Serial.print(",");
  Serial.print(h3); Serial.print(",");
  Serial.println(h4); 

  delay(20); 
}