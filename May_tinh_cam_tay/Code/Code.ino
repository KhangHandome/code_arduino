#include "LiquidCrystal.h"

/* Khai bao cac chan dung cho LCD */
/* Thu tu : RS,E,D4 D5 D6 D7*/
LiquidCrystal ManHinh(13,12,11,10,9,8);

/* Che do tinh toan hoac che do nhap */
#define CHEDO_NHAP 0 
#define CHEDO_TINH_TOAN 1 

/* Khai bao hang va cot tuong ung với arduino */
const int Row[4] = { 7,6,5,4};
const int Col[4] = { 3,2,1,0};

/* Mảng 2 chiều lưu các giá trị tương ứng khi nhấn phím */
char mang_ban_phim[4][4] = {{'1','2','3','+'},{'4','5','6','-'},{'7','8','9','x'},{'.','0','/','='}};

/* Chuỗi các ký tự đầu vào nhập từ bàn phím */
char dau_vao[20] = {0};

/* Các số cần tính toán */
int so_dau_tien ; 
int so_thu_hai  ;
/* Các phép toán */
char phep_toan  ; 

/* Kết quả tính toán */
int ket_qua = 0 ; 

/* Thứ tự các ký tự đầu vào */
int index_input = 0 ; 
int che_do = CHEDO_TINH_TOAN ; 

void setup() {
  int counter = 0 ; 
  // put your setup code here, to run once:
  ManHinh.begin(16,02);
  ManHinh.setCursor(0,0);
  ManHinh.print("May tinh cam tay");
  delay(1000);
  ManHinh.clear();
  for ( counter = 0 ; counter < 4 ; counter ++ )
  {
    pinMode(Row[counter], OUTPUT);
  }
  for ( counter = 0 ; counter < 4 ; counter ++ )
  {
    pinMode(Col[counter], INPUT);
  }
  ManHinh.setCursor(0,0);
}

int tinh_toan() {
  int nums[20] = {0};
  char ops[20] = {0};
  int nNums = 0, nOps = 0;

  // B1: tách số và toán tử từ dau_vao
  int i = 0;
  while (dau_vao[i] != 0) {
    if (dau_vao[i] >= '0' && dau_vao[i] <= '9') {
      int val = 0;
      while (dau_vao[i] >= '0' && dau_vao[i] <= '9') {
        val = val * 10 + (dau_vao[i] - '0');
        i++;
      }
      nums[nNums++] = val;
    } else {
      ops[nOps++] = dau_vao[i];
      i++;
    }
  }

  // B2: xử lý * và /
  for (int j = 0; j < nOps; j++) {
    if (ops[j] == 'x' || ops[j] == '/') {
      if (ops[j] == 'x')
        nums[j] = nums[j] * nums[j + 1];
      else
        nums[j] = nums[j] / nums[j + 1];

      // dồn mảng số
      for (int k = j + 1; k < nNums - 1; k++)
        nums[k] = nums[k + 1];
      nNums--;

      // dồn mảng toán tử
      for (int k = j; k < nOps - 1; k++)
        ops[k] = ops[k + 1];
      nOps--;

      j--; // xét lại vị trí này
    }
  }

  // B3: xử lý + và -
  int result = nums[0];
  for (int j = 0; j < nOps; j++) {
    if (ops[j] == '+')
      result += nums[j + 1];
    else if (ops[j] == '-')
      result -= nums[j + 1];
  }

  // Hiển thị kết quả
  ManHinh.setCursor(0, 1);
  ManHinh.print("Result:");
  ManHinh.print(result);

  // Reset dau_vao
  for (int j = 0; j < sizeof(dau_vao) / sizeof(char); j++)
    dau_vao[j] = 0;
  index_input = 0;

  return result;
}

void loop() {
  char ky_tu ; 
  // put your main code here, to run repeatedly:
  int counter_row = 0 ; 
  int counter_colum = 0 ; 
  for ( counter_row = 0 ; counter_row < 4 ; counter_row ++)
  {
    digitalWrite(Row[counter_row], HIGH);
    delay(20);
    for (counter_colum = 0 ; counter_colum < 4 ; counter_colum ++)
    {
      if ( digitalRead(Col[counter_colum]) == HIGH)
      {
        while(digitalRead(Col[counter_colum]) == HIGH);
        ky_tu = mang_ban_phim[counter_row][counter_colum];
        if ( ky_tu == '=')
        {
          tinh_toan();
          index_input = 0 ; 
          che_do = CHEDO_NHAP;
        }
        else
        {
          if(che_do == CHEDO_NHAP)
          {
            che_do = CHEDO_TINH_TOAN;
            ManHinh.clear();
            ManHinh.setCursor(0,0);
          }
          ManHinh.print(ky_tu);
          dau_vao[index_input] = ky_tu;
          index_input = index_input + 1; 
        }
      }
    }
    digitalWrite(Row[counter_row], LOW);
  }
  delay(5);
}
