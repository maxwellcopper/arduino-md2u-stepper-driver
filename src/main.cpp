#include <Arduino.h>


//PAKE 1 Pulse Input method -> 1P/2P set ON
#define CW_PIN  A1
#define DIR_PIN A2 //CCW PIN, in 1 pulse method
#define HOLD_OFF  A3

#define D1_PIN 1
#define D2_PIN 2
#define D3_PIN 3


#define STEP_ANGLE    1.8f 
#define RESOLUTION    1 //OFF ON OFF -> check ms1 ms2 ms3 selection 
#define SET_STEP_ANGLE  STEP_ANGLE/RESOLUTION
#define STEP_PER_REV  360/(STEP_ANGLE/RESOLUTION)
/*
set step angle = 1.8/10 = 0.18 degree per step
step per revolution = 360 / 0.18 = 2000 step per revolution
jadi... untuk mencapai satu putaran dibutuhkan 2000 step atau 2000 pulse
*/

//maximum speed 
#define MINIMUM_PERIOD 1400 //res 1
// #define MINIMUM_PERIOD 300 //res 4
// #define MINIMUM_PERIOD 210 //res 5
// #define MINIMUM_PERIOD 45 //res 20

#define KANAN   LOW
#define KIRI   HIGH
#define FULL    1
#define HALF    2
#define QUARTER 4
void move(int direction, int speedPercantage, int divStep);
void pulse_on(int divStep, int speedPercentage);

 
void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(CW_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);
  pinMode(HOLD_OFF, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(D1_PIN, OUTPUT);
  pinMode(D2_PIN, OUTPUT);
  pinMode(D3_PIN, OUTPUT);
  Serial.print("step/rev : "); Serial.println(STEP_PER_REV, 1);
  
  analogWrite(HOLD_OFF, LOW); //release locking torque when off >> bisa diputer manual 
  analogWrite(DIR_PIN, LOW);
  analogWrite(CW_PIN, LOW);
  digitalWrite(D3_PIN, HIGH);

}

uint32_t start = 0;
uint32_t timeMove = 0;

void loop() {
  // put your main code here, to run repeatedly:
  Serial.print("start "); Serial.print(STEP_PER_REV); Serial.println(" step");
  start = millis();
  move(KANAN, 100, FULL); //puter kanan, speed 100%, 1 putaran full 
  timeMove = millis() - start;
  Serial.print("time : "); Serial.println(timeMove);
  Serial.println();
  // Seri
  delay(1000);
  

  // int tempSpeed = 100;
  // for(int i = 0; i < 4; i++){
  //   move(KIRI, tempSpeed, QUARTER); //puter kiri, speed 100% - 75% - 50% - 25%, puter 1/4
  //   tempSpeed -= 25;
  //   delay(1000);    
  // }

  // for(int i = 0; i < 2; i++){
  //   move(KANAN, 5, HALF); //puter kanan, speed 5%, 1/2 putaran
  //   delay(1000);
  // }

  // delay(1000);
}



#if 0
// KANAN_full_pulse2();
// KANAN_full();
// reverse_full();
  // delay(2000);
  // KANAN_half();
  // delay(2000);
  // reverse_half();
  // delay(2000);
#endif


  // digitalWrite(LED_BUILTIN, HIGH);
  // delay(1000);
  // digitalWrite(LED_BUILTIN, LOW);
  // delay(1000);

// }


// void forward_full(int speedPercantage){
//   if(speedPercantage > 100 || speedPercantage < 0) speedPercantage = 0;
//   long pulseWidth = (map(speedPercantage, 100, 0, 300, 1000))/2;

//   digitalWrite(DIR_PIN, FORWARD); //direction forward 
//   for(int i = 0; i < STEP_PER_REV; i++){
//     digitalWrite(CW_PIN, HIGH);
//     delayMicroseconds(pulseWidth);
//     digitalWrite(CW_PIN, LOW);
//     delayMicroseconds(pulseWidth);
//   }
// }
#define FULL    1
#define HALF    2
#define QUARTER 4

void move(int direction, int speedPercantage, int divStep){
  digitalWrite(DIR_PIN, direction);
  pulse_on(divStep, speedPercantage);
}


void pulse_on(int divStep, int speedPercentage){
  if(speedPercentage > 100 || speedPercentage < 0) speedPercentage = 0;
  long pulseWidth = (map(speedPercentage, 100, 0, MINIMUM_PERIOD, 1000))/2;

  for(int i = 0; i < (STEP_PER_REV)/divStep; i++){
    digitalWrite(CW_PIN, HIGH);
    delayMicroseconds(pulseWidth);
    digitalWrite(CW_PIN, LOW);
    delayMicroseconds(pulseWidth);
  }
}