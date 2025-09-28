/* Khai bao thu vien de dieu khien man hinh LCD 1602*/
#include <LiquidCrystal.h>

// Khai báo chân LCD: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(7, 6, 5, 4, 3, 2);

const int LM35_PIN = A0;  // LM35 OUT nối vào A0
const int LED_PIN  = 13;  // LED điều khiển (có sẵn trên Arduino UNO)

float threshold = 30.0;   // Ngưỡng nhiệt độ mặc định (°C)

void setup() {
  lcd.begin(16, 2);        // Khởi tạo LCD 16x2
  lcd.setCursor(0, 0);     
  pinMode(LED_PIN, OUTPUT);

  Serial.begin(9600);      // Bật UART, tốc độ baud = 9600

}

void loop() {
  // Đọc nhiệt độ từ LM35
  int adcValue = analogRead(LM35_PIN);       
  float voltage = adcValue * (5.0 / 1023.0); 
  float temperature = voltage * 100.0;       

 // Hiển thị lên LCD
  lcd.setCursor(0, 0);
  lcd.print("Thuc: ");
  lcd.print(temperature, 1);  // Nhiệt độ thực tế
  lcd.print("C   ");

  lcd.setCursor(0, 1);
  lcd.print("Dat:  ");
  lcd.print(threshold, 1);    // Ngưỡng cài đặt
  lcd.print("C   ");   

  // Gửi dữ liệu ra UART
  Serial.println(temperature, 1);

  // Đọc dữ liệu từ UART nếu có
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');  // Đọc đến khi xuống dòng
    input.trim();  // Xóa ký tự trắng

    if (input.length() > 0) {
      threshold = input.toFloat();  // Chuyển sang số thực
      Serial.print("Nguong moi: ");
      Serial.println(threshold);
    }
  }

  // So sánh nhiệt độ với ngưỡng và điều khiển LED
  if (temperature >= threshold) {
    digitalWrite(LED_PIN, HIGH);  // Bật LED
  } else {
    digitalWrite(LED_PIN, LOW);   // Tắt LED
  }

  delay(500); // Cập nhật mỗi 0.5 giây
}
