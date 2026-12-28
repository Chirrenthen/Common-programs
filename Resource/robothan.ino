#include <SoftwareSerial.h>

const int ENA=5;
const int IN1 = 7;
const int IN2 =8; 
const int ENB=6;
const int IN3 =9;
const int IN4=10;

const int LINE_L=2;
const int LINR_R =3; 
const int IR_OBJECT = 4; 
const int TRIG_PIN=11; 
const int ECHO_PIN=12;

const int BT_TX = A1;
const int BT_RX = A0;


SoftwareSerial(BT_RX), (BT_TX);

long distanceCm =0;
char command='A';

int s;

bool voiceMode = false, linemode=true;

void setup(){
  pinMode(ENA,OUTPUT);
  pinMode(IN1,OUTPUT);
  pinMode(IN2,OUTPUT);
  pinMode(ENB,OUTPUT);
  pinMode(IN3,OUTPUT);
  pinMode(IN4,OUTPUT);
  
  pinMode(LINE_L,INPUT);
  pinMode(LINR_R,INPUT);
  pinMode(IR_OBJECT,INPUT);
  pinMode(TRIG_PIN,OUTPUT);
  pinMode(ECHO_PIN,INPUT);

  Serial.begin(9600);
  BT.begin(9600);

  stopRobot();
}

void loop(){
  readVoiceCommand();
  distanceCm=readDistance();
  if(voiceMode){
    runVoiceMode();
  } else if(lineMode){
    followLine();
  }
  else{
    avoidObstacle();
  }

}

void readVoiceCommand(){
  if(BT.available()){
    command = BT.read();

    if(command == 'V'){
      voiceMode = true;
    }else if(command == 'L'){
      voiceMode=false;
      lineMode=true;
    }else if (command == 'A'){
      voiceMode=false;
      lineMode = false;
    }else if(command == 'S'){
      stopRobot();
    }
  }
}

void runVoiceMode(){
  if(command = 'F'){
    moveForward(180);
  }else if (command == 'B'){
    moveBackward(180);
  }else if (command == 'L'){
    turnLeft(150);
  }else if(command == 'R'){
    turnRight(150);
  }else if(command == 'S'){
    stopRobot();
  }else{
    stopRobot();
  }
}

long readDistance(){
  digitalWrite(TRIG_PIN, LOW);
  delay(2);
  digitalWrite(TRIG_PIN, HIGH);
  delay(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration pulseIn(ECHO_PIN, HIGH, 30000);
  
  float distance = duration * 0.0343 / 2;
}

void followLine(){
  int leftState = digitalRead(LINE_L);
  int rightState = digitalRead(LINE_R);

  if(leftState == 1 && rightState == 1){
    moveForward(150);
  }else if(leftState == 0 && rightState == 1){
    turnRight(130);
  }else if(leftState == 1 && rightState == 0){
    turnLeft(130);
  }else {
    stopRobot();
  }
}

void avoidObstacle(){
  int objectState=digitalRead(IR_OBJECT);
  if(distanceCm < 20 && objectState == HIGH){
    stopRobot();
    delay(200);
    turnRight(130);
    delay(350);
    stopRobot();
  }else moveForward(int s)
}

void turnRight(int s) {
  analogWrite(ENA, s);
  analogWrite(ENB, s);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
 
}
void turnLeft(int s) {
  analogWrite(ENB, s);
  analogWrite(ENA, s);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}
void moveForward(int s) {
  analogWrite(ENA, s);
  analogWrite(ENB, s);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}
void stopRobot(int s) {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void moveBackward(int s) {
  analogWrite(ENA, s);
  analogWrite(ENB, s);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}