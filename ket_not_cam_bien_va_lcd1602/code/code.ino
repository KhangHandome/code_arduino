/* Khai bao thu vien de dieu khien man hinh LCD 1602*/
#include <LiquidCrystal.h>

// Khai báo chân LCD: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(7, 6, 5, 4, 3, 2);

const int LM35_PIN = A0; // LM35 OUT nối vào A0

void setup() {
  lcd.begin(16, 2);  // Khởi tạo LCD 16x2
  lcd.setCursor(0, 0);  // Đặt con trỏ của màn hình LCD 1602 ở vị trị (0,0)
  lcd.print("Nhiet do:");  // In ra màn hình chữ nhiệt độ 
}

void loop() {
  int adcValue = analogRead(LM35_PIN);       // Đọc ADC (0–1023) 
  float voltage = adcValue * (5.0 / 1023.0); // Quy đổi điện áp
  float temperature = voltage * 100.0;       // LM35: 10mV = 1°C

  lcd.setCursor(0, 1);
  lcd.print(temperature);
  lcd.print(" C   "); // Xóa giá trị thừa nếu số ngắn hơn trước đó

  delay(100); // Cập nhật 0.1 giây
}
