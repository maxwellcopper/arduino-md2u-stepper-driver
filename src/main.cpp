#include <Arduino.h>

//Driver : Autonics 2-phase Stepper Motor Driver - MD2U-MD20
//Motor : Autonics Unipolar 2phase Stepper Motor - A16K-G268

//PAKE 1 Pulse Input method -> 1P/2P set ON
#define CW_PIN  A1
#define DIR_PIN A2 //CCW PIN, in 1 pulse method
#define ENABLE_PIN  A3 //in tb6600 enable pin 

#define STEP_ANGLE    1.8f 
#define RESOLUTION    4 //OFF OFF OFF -> check ms1 ms2 ms3 selection 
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
#define SEPER10 10

void move(int direction, int speedPercantage, int divStep);
void pulse_on(int divStep, int speedPercentage);

 
#define BTBLUE_PIN   2
#define BTGREEN_PIN   3

/////interrupt event/////
volatile int state = 0;
volatile unsigned long last_interrupt_time = 0;

void btBlue_clickEvent(){
  unsigned long interrupt_time = millis();
  if (interrupt_time - last_interrupt_time > 200) {
      state = 1;
  }
  last_interrupt_time = interrupt_time;
}

void btGreen_clickEvent(){
  unsigned long interrupt_time = millis();
  if (interrupt_time - last_interrupt_time > 200) {
      state = 2;
  }
  last_interrupt_time = interrupt_time;
}
///////////////////////////


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(CW_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);
  pinMode(ENABLE_PIN, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  
  pinMode(BTBLUE_PIN, INPUT_PULLUP);
  pinMode(BTGREEN_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(BTBLUE_PIN), btBlue_clickEvent, FALLING);
  attachInterrupt(digitalPinToInterrupt(BTGREEN_PIN), btGreen_clickEvent, FALLING);
  
  Serial.print("step/rev : "); Serial.println(STEP_PER_REV, 1);
  
  analogWrite(ENABLE_PIN, LOW); //release locking torque when off >> bisa diputer manual 
  analogWrite(DIR_PIN, LOW);
  analogWrite(CW_PIN, LOW);

}

#if 0 //tes exti
void loop(){
  Serial.println(state);
  if(state > 0){
    digitalWrite(LED_BUILTIN, 1);
  }
  else { digitalWrite(LED_BUILTIN, 0);}

  delay(1000);
}
#endif 

void startTest(){
  for(int i=0; i < 4; i++){ //kiri 4x di 10
    move(REVERSE, 50, FULL);
    delay(500);
  }
  delay(500);

  for(int i=0; i<9; i++){ //kanan berhenti di 20
    move(FORWARD, 50, SEPER10);
  }
  delay(1000);

  for(int i=0; i<2; i++){ //ulangi 2 kali 
    move(FORWARD, 50, FULL);
    delay(500);
  }
  delay(1000);

  for(int i=0; i<1; i++){ //kiri berhenti di 30
    move(REVERSE, 50, SEPER10);
  }
  delay(1000);
  move(REVERSE, 50, FULL);
  delay(1000);

  for(int i=0; i<9; i++){ //kanan berhenti di 40
      move(FORWARD, 50, SEPER10);
  }
  delay(1000);

  for(int i=0; i<9; i++){ //kiri berhenti di 30
    move(REVERSE, 50, SEPER10);
  }
  delay(1000);  

  for(int i=0; i<2; i++){ //kiri berhenti di 10
    move(FORWARD, 50, SEPER10);
  }
  delay(1000);

  Serial.println(state);
}

int currState = 0;

void loop() {
  // put your main code here, to run repeatedly:
  if(state == 1){
    startTest();
    state = 0;
  }

  else if(state == 2){
    currState = 2;
    for(int i = 0; i < 100; i++){
      startTest();
      if(currState != state) {
        state = 0;
        return;
      }
    }
  }
  
#if 0 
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
#endif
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
