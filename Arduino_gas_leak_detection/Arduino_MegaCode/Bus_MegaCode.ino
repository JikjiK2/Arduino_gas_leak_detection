//GLCD 헤더
#include <openGLCD.h>
#include <openGLCD_Buildinfo.h>
#include <openGLCD_Config.h>

//GLCD에 출력할 비트맵 이미지 헤더
#include <bitmaps/Fire.h>

//TLCD 
#include <LiquidCrystal.h>

//I2C 통신 우노(마스터) 메가(슬레이브)
#include <Wire.h>
#define SLAVE 4 //슬레이브 주소

//스피커
int speakerPin = 57;
int value;

//GLCD에 Fire 비트맵 출력
Image_t icon; // 표시할 이미지 데이터

//TLCD
LiquidCrystal lcd(44, 45, 46, 47, 48, 49); // LCD 연결

void Tlcd_Gas();
void Speaker();

void setup() {  
  
  Wire.begin(SLAVE);
  Wire.onReceive(receiveFromMaster);
  
  Serial.begin(9600);
  icon = Fire; // 표시할 이미지 지정   
  GLCD.Init(); // GLCD 초기화 
  
  lcd.begin(16, 2);  
}

//Tlcd 출력
void Tlcd_Gas(){
    lcd.begin(16, 2); //TLCD 초기화
    lcd.setCursor(3,0); //(3,0)에서 시작
    lcd.print("Gas Leak!!"); // 문자열 출력
    lcd.setCursor(3,1); //(3,1)에서 시작
    lcd.print("Gas Leak!!"); // 문자열 출력
}

//사이렌 소리
void Speaker(){
  int s=1; //사이렌 소리를 주기적으로 내기 위한 변수
  if(value < 500){
    Serial.println("X");
    noTone(speakerPin); //스피커 소리를 끔
    return;
  }
  if(value >= 500){
    for(int i = 262; i <=523; i+=s){
      if(i==523 || i==261){
        s*=-1;
      }
      tone(speakerPin, i);  //i의 값에 따라 스피커에서 소리가 남
      delay(10);
      if(value < 500){
        Serial.println("X");
        noTone(speakerPin); //스피커 소리를 끔
        break;
      }
    }
  }
}

void loop() {
  if(value > 500){    
    GLCD.DrawBitmap(icon, 0, 0); // (0,0) 이미지 표시
    GLCD.DrawBitmap(icon, 64, 0);// (64,0) 이미지 표시
    Tlcd_Gas(); //TLCD에 글자 출력 함수
    Speaker();  //스피커 소리를 내는 함수
  }
  //500이 넘지 않으면 출력하지 않기 위해 계속 초기화
  else{
    GLCD.Init();
    lcd.begin(16, 2);
  }
}
//i2c 통신으로 값 받아오는 함수
void receiveFromMaster(int bytes) {  
    byte r1 = Wire.read();  //2바이트 정숫값을 위한 변수
    byte r2 = Wire.read();  //2바이트 정숫값을 위한 변수
    value = (r1 << 8) + r2; //1바이트씩 받아온 정숫값을 하나로 표현(받고자 하는 값)
    Serial.print("I got ");
    Serial.println(value);  
}
