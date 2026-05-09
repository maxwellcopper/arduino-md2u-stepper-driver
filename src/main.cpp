#include <Arduino.h>

//Driver : Autonics 2-phase Stepper Motor Driver - MD2U-MD20
//Motor : Autonics Unipolar 2phase Stepper Motor - A16K-G268

//PAKE 1 Pulse Input method -> 1P/2P set ON
#define CW_PIN  A1
#define DIR_PIN A2 //CCW PIN, in 1 pulse method
#define ENABLE_PIN  A3 //in tb6600 enable pin 

#define STEP_ANGLE    1.8f 
#define RESOLUTION    1 //OFF OFF OFF -> check ms1 ms2 ms3 selection 
#define SET_STEP_ANGLE  STEP_ANGLE/RESOLUTION
#define STEP_PER_REV  360/(STEP_ANGLE/RESOLUTION)
/*
set step angle = 1.8/10 = 0.18 degree per step (misal step angle = 10)
step per revolution = 360 / 0.18 = 2000 step per revolution
jadi... untuk mencapai satu putaran dibutuhkan 2000 step atau 2000 pulse
*/
//maximum speed based on minimum period 
#define MINIMUM_PERIOD    1400 //res 20 (in uS)

#define FORWARD   LOW
#define REVERSE   HIGH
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
  pinMode(ENABLE_PIN, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.print("step/rev : "); Serial.println(STEP_PER_REV, 1);
  
  analogWrite(ENABLE_PIN, HIGH); //release locking torque when off >> bisa diputer manual 
  analogWrite(DIR_PIN, LOW);
  analogWrite(CW_PIN, LOW);

}


void loop() {
  // put your main code here, to run repeatedly:
  move(FORWARD, 100, FULL); //puter kanan, speed 100%, 1 putaran full 
  delay(2000);
  

  int tempSpeed = 100;
  for(int i = 0; i < 4; i++){
    move(REVERSE, tempSpeed, QUARTER); //puter kiri, speed 100% - 75% - 50% - 25%, puter 1/4
    tempSpeed -= 25;
    delay(1000);    
  }

  for(int i = 0; i < 2; i++){
    move(FORWARD, 5, HALF); //puter kanan, speed 5%, 1/2 putaran
    delay(1000);
  }

  delay(2000);
}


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