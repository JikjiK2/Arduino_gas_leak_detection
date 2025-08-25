//블루투스
#include <SoftwareSerial.h>                // Serial 통신을 하기 위해 선언​
SoftwareSerial BTSerial(3, 2);

//I2C 통신 우노(마스터) 메가(슬레이브)
#include <Wire.h>
#define SLAVE 4

//int digital_gas_val = 7;  // 가스 감지 센서 디지털 값

int anal = analogRead(A7); // 가스 감지 센서 아날로그 값

//팬 돌리기 위한 변수
int INA = 4;
int INB = 5;

void setup(){
    // Wire 라이브러리 초기화, 슬레이브로 참여하기 위해서는 주소를 지정
    Wire.begin();
    Serial.begin(9600); 
    pinMode(INA,OUTPUT); pinMode(INB,OUTPUT); // 팬 돌리기
    BTSerial.begin(9600);                     // 블루투스
    pinMode(A7, INPUT);                       // 가스 감지 아날로그
}
//i2c통신을 위한 함수
void i2c(){
    int gas = analogRead(A7); //가스 감지 아날로그 값
    Wire.beginTransmission(SLAVE);  //i2c 통신 전송 시작
    Wire.write(gas >> 8);   //버퍼에 쓰기
    Wire.write(gas & 0xFF); //버퍼에 쓰기
    Wire.endTransmission(SLAVE); //실제 데이터 전송
    Serial.print("I sent ");
    Serial.println(gas); //송신 데이터 출력
}

void loop() {   
  
    //가스감지
    int gas = analogRead(A7);
    i2c();

    //블루투스를 통해 스마트폰 어플에서 버튼을 누르면 a 또는 b값을 받음
    if(BTSerial.read()=='a'){
      digitalWrite(INA,LOW); 
      digitalWrite(INB,HIGH); 
      Serial.write(BTSerial.read());
    }
    if(BTSerial.read()=='b'){
      digitalWrite(INA,LOW); 
      digitalWrite(INB,LOW); 
      Serial.write(BTSerial.read());
    }
    //600이 넘으면 자동으로 팬 작동
    if(gas > 600){
      digitalWrite(INA,LOW); 
      digitalWrite(INB,HIGH); 
    }
    //블루투스를 통해 가스 감지 센서 값을 스마트폰으로 값 전송    
    BTSerial.println(analogRead(A7));  
   
    delay(1000);
}
