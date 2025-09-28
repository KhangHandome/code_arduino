#include <TimerOne.h>        // Thư viện TimerOne để cấu hình Timer1 dễ dàng
#include <LiquidCrystal.h>   // Thư viện LCD1602

// Khai báo kết nối LCD1602: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(9, 8, 7, 6, 5, 4);

// ----------------- Biến toàn cục -----------------
volatile unsigned long pulseCount = 0;   // Biến đếm số xung từ encoder (tăng trong ISR)
const int encoderPin = 2;                // Encoder nối vào chân D2 (INT0 trên Arduino UNO)
const int pulsesPerRevolution = 24;      // Số xung encoder tạo ra trên mỗi vòng quay

float rpm = 0; // Biến lưu tốc độ quay (RPM)

// ----------------- ISR ngắt ngoài -----------------
// Hàm này sẽ được gọi mỗi khi encoder phát hiện 1 xung (cạnh lên)
// Mục đích: chỉ cần tăng bộ đếm pulseCount
void pulseISR() {
  pulseCount++;
}

// ----------------- ISR ngắt Timer -----------------
// Hàm này được gọi tự động bởi Timer1 sau mỗi khoảng thời gian đã cấu hình
// Ở đây Timer1 được set = 1s (1.000.000 µs)
// Mỗi giây, ta lấy số xung đếm được, tính ra RPM
void timerISR() {
  unsigned long pulses = pulseCount; // Lấy số xung trong 1 giây
  pulseCount = 0;                    // Reset bộ đếm về 0 cho chu kỳ tiếp theo

  // Vì đếm xung trong đúng 1 giây, số xung = tần số (Hz)
  float frequency = pulses;

  // Tính RPM:
  //   - frequency / pulsesPerRevolution = số vòng/giây
  //   - Nhân 60 để đổi sang vòng/phút
  rpm = (frequency / pulsesPerRevolution) * 60.0;
}

// ----------------- Hàm setup() -----------------
void setup() {
  // Khởi tạo LCD
  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Do toc do DC");  // In tiêu đề trên dòng 1 LCD

  // Cấu hình encoder pin
  pinMode(encoderPin, INPUT_PULLUP); // Kéo lên mức cao nội bộ để chống nhiễu

  // Gắn ngắt ngoài: cạnh lên (RISING) trên D2 sẽ gọi hàm pulseISR()
  attachInterrupt(digitalPinToInterrupt(encoderPin), pulseISR, RISING);

  // Cấu hình Timer1:
  //   - initialize(1000000) = 1.000.000 µs = 1 giây
  //   - Cứ 1 giây, Timer1 sẽ gọi hàm timerISR()
  Timer1.initialize(1000000);
  Timer1.attachInterrupt(timerISR);
}

// ----------------- Hàm loop() -----------------
void loop() {
  // Hiển thị RPM ra LCD ở dòng 2
  lcd.setCursor(0, 1);
  lcd.print("RPM: ");
  lcd.print(rpm);
  lcd.print("    "); // Thêm khoảng trắng để xoá số dư thừa khi số giảm
  delay(200); // Cập nhật LCD mỗi 0.2 giây (không ảnh hưởng đến tính toán RPM vì dùng Timer1 riêng)
}
