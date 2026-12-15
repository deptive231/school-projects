//link to WOKWI hardaware simulator
//https://wokwi.com/projects/393516103614228481
const int button1 = 7; 
const int button2 = 5; 
const int button3 = 4; 

const int P1Led =  6; 
const int P2Led = 10; 
const int P3Led =  9; 

const int buzzer       =8; 
const int resetGame    =3; 
const int continueGame =2; 

int P1Stopped = 0; 
int P2Stopped = 0; 
int P3Stopped = 0; 

int contInt = 0; 
int rstInt  = 0; 

void setup() {

  pinMode(P1Led, OUTPUT); 
  pinMode(P2Led, OUTPUT); 
  pinMode(P3Led, OUTPUT); 

  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);
  pinMode(button3, INPUT_PULLUP);

  pinMode(continueGame, INPUT_PULLUP); 
  attachInterrupt(digitalPinToInterrupt(continueGame), continueInt, FALLING); 

  pinMode(resetGame, INPUT_PULLUP); 
  attachInterrupt(digitalPinToInterrupt(resetGame), resetInt, FALLING); 
}

void loop() {

  if (rstInt == 1){
    rstInt = 0;    
    analogWrite (P1Led, 0);
    analogWrite (P2Led, 0);
    analogWrite (P3Led, 0);
  }
  
  if (digitalRead(button1) == 0 && P1Stopped == 0){
    P1Stopped = 1;                                 
    buttonWasPressed (P1Led);                      
}
  if (digitalRead(button2) == 0 && P2Stopped == 0){
    P2Stopped = 1;                                 
    buttonWasPressed (P2Led);                     
}
  if (digitalRead(button3) == 0 && P3Stopped == 0){
    P3Stopped = 1;                                 
    buttonWasPressed (P3Led);                     
}

}

void buttonWasPressed(int playerLed) { 

  while ( contInt == 0  && rstInt== 0)  { 
    fadeUp  (playerLed);                  
    fadeDown(playerLed);                  
       
 }
  analogWrite(playerLed, 5); 
  contInt= 0;               
    
}
  
void fadeUp (int pinNumber){ 
  int lightIncrement = 5; 
  int level = 0;          
  
  while( level <= 255){             
    analogWrite(pinNumber, level);  
    level = level + lightIncrement; 
    delay(10);                      
  }
}

void fadeDown ( int pinNumber){ 
  int lightIncrement = 5;       
  int level = 255;              
 
  while ( level >= 0){             
    analogWrite(pinNumber, level);  
    level = level - lightIncrement; 
    delay(10);                      
  }

}

void continueInt(){ 
   
   contInt = 1;     
  
}

void resetInt(){
  
  rstInt = 1;
    
  P1Stopped = 0; 
  P2Stopped = 0; 
  P3Stopped = 0; 
  
}
