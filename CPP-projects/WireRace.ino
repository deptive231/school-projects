//link to WOKWI HardWare simulator
//https://wokwi.com/projects/394964965108122625
#define NOTE_B0  31
#define NOTE_C1  33
#define NOTE_CS1 35
#define NOTE_D1  37
#define NOTE_DS1 39
#define NOTE_E1  41
#define NOTE_F1  44
#define NOTE_FS1 46
#define NOTE_G1  49
#define NOTE_GS1 52
#define NOTE_A1  55
#define NOTE_AS1 58
#define NOTE_B1  62
#define NOTE_C2  65
#define NOTE_CS2 69
#define NOTE_D2  73
#define NOTE_DS2 78
#define NOTE_E2  82
#define NOTE_F2  87
#define NOTE_FS2 93
#define NOTE_G2  98
#define NOTE_GS2 104
#define NOTE_A2  110
#define NOTE_AS2 117
#define NOTE_B2  123
#define NOTE_C3  131
#define NOTE_CS3 139
#define NOTE_D3  147
#define NOTE_DS3 156
#define NOTE_E3  165
#define NOTE_F3  175
#define NOTE_FS3 185
#define NOTE_G3  196
#define NOTE_GS3 208
#define NOTE_A3  220
#define NOTE_AS3 233
#define NOTE_B3  247
#define NOTE_C4  262
#define NOTE_CS4 277
#define NOTE_D4  294
#define NOTE_DS4 311
#define NOTE_E4  330
#define NOTE_F4  349
#define NOTE_FS4 370
#define NOTE_G4  392
#define NOTE_GS4 415
#define NOTE_A4  440
#define NOTE_AS4 466
#define NOTE_B4  494
#define NOTE_C5  523
#define NOTE_CS5 554
#define NOTE_D5  587
#define NOTE_DS5 622
#define NOTE_E5  659
#define NOTE_F5  698
#define NOTE_FS5 740
#define NOTE_G5  784
#define NOTE_GS5 831
#define NOTE_A5  880
#define NOTE_AS5 932
#define NOTE_B5  988
#define NOTE_C6  1047
#define NOTE_CS6 1109
#define NOTE_D6  1175
#define NOTE_DS6 1245
#define NOTE_E6  1319
#define NOTE_F6  1397
#define NOTE_FS6 1480
#define NOTE_G6  1568
#define NOTE_GS6 1661
#define NOTE_A6  1760
#define NOTE_AS6 1865
#define NOTE_B6  1976
#define NOTE_C7  2093
#define NOTE_CS7 2217
#define NOTE_D7  2349
#define NOTE_DS7 2489
#define NOTE_E7  2637
#define NOTE_F7  2794
#define NOTE_FS7 2960
#define NOTE_G7  3136
#define NOTE_GS7 3322
#define NOTE_A7  3520
#define NOTE_AS7 3729
#define NOTE_B7  3951
#define NOTE_C8  4186
#define NOTE_CS8 4435
#define NOTE_D8  4699
#define NOTE_DS8 4978
#define REST      0
//Player 1 Variables
const int p1GoHome  =  8; // Home LED
const int p1Start   =  9; // GO LED
const int p1Won     = 10; //WIN LED
const int p1AtStart =  2; //Start button
const int p1OnWire  =  3; // Wire button
const int p1AtEnd   =  4; // End button
int p1InGame = 0;
int p1Winner = 0;
//Player 2 Variables
const int p2GoHome   = 11; 
const int p2Start = 12;
const int p2Won      = 13;
const int p2AtStart  =  5;
const int p2OnWire   =  6;
const int p2AtEnd    =  7;
int p2InGame  = 0;
int p2Winner = 0;

//Other Variables
const int buzzer = A0;
int startTheGame =  0;
int theWinnerIs =   0;
int p1PlayingGame = 0;
int p2PlayingGame = 0;
int tempo = 140;
int lightShow = 0;
int melody[] = {

  // Take on me, by A-ha
  // Score available at https://musescore.com/user/27103612/scores/4834399
  // Arranged by Edward Truong

  NOTE_FS5,8, NOTE_FS5,8,NOTE_D5,8, NOTE_B4,8, REST,8, NOTE_B4,8, REST,8, NOTE_E5,8, 
  REST,8, NOTE_E5,8, REST,8, NOTE_E5,8, NOTE_GS5,8, NOTE_GS5,8, NOTE_A5,8, NOTE_B5,8,
  NOTE_A5,8, NOTE_A5,8, NOTE_A5,8, NOTE_E5,8, REST,8, NOTE_D5,8, REST,8, NOTE_FS5,8, 
  REST,8, NOTE_FS5,8, REST,8, NOTE_FS5,8, NOTE_E5,8, NOTE_E5,8, NOTE_FS5,8, NOTE_E5,8,
  NOTE_FS5,8, NOTE_FS5,8,NOTE_D5,8, NOTE_B4,8, REST,8, NOTE_B4,8, REST,8, NOTE_E5,8, 
  
  REST,8, NOTE_E5,8, REST,8, NOTE_E5,8, NOTE_GS5,8, NOTE_GS5,8, NOTE_A5,8, NOTE_B5,8,
  NOTE_A5,8, NOTE_A5,8, NOTE_A5,8, NOTE_E5,8, REST,8, NOTE_D5,8, REST,8, NOTE_FS5,8, 
  REST,8, NOTE_FS5,8, REST,8, NOTE_FS5,8, NOTE_E5,8, NOTE_E5,8, NOTE_FS5,8, NOTE_E5,8,
  NOTE_FS5,8, NOTE_FS5,8,NOTE_D5,8, NOTE_B4,8, REST,8, NOTE_B4,8, REST,8, NOTE_E5,8, 
  REST,8, NOTE_E5,8, REST,8, NOTE_E5,8, NOTE_GS5,8, NOTE_GS5,8, NOTE_A5,8, NOTE_B5,8,
  
  NOTE_A5,8, NOTE_A5,8, NOTE_A5,8, NOTE_E5,8, REST,8, NOTE_D5,8, REST,8, NOTE_FS5,8, 
  REST,8, NOTE_FS5,8, REST,8, NOTE_FS5,8, NOTE_E5,8, NOTE_E5,8, NOTE_FS5,8, NOTE_E5,8,
  
};
int notes = sizeof(melody) / sizeof(melody[0]) / 2;

// this calculates the duration of a whole note in ms
int wholenote = (60000 * 4) / tempo;

int divider = 0, noteDuration = 0;

void setup() {
  // put your setup code here, to run once:
  //both player pinmodes
   DDRB = B111111;
  //Player 1 Pin Modes
  pinMode(p1AtStart, INPUT_PULLUP);
  pinMode(p1OnWire,  INPUT_PULLUP);
  pinMode(p1AtEnd,   INPUT_PULLUP);
  //Player 2 Pin Modes
  pinMode(p2AtStart, INPUT_PULLUP);
  pinMode(p2OnWire,  INPUT_PULLUP);
  pinMode(p2AtEnd,   INPUT_PULLUP);

  pinMode (buzzer, OUTPUT);
  tone(buzzer, 500, 1000);
  delay(1000);
  tone(buzzer, 600, 3000);
  delay(1000);
  tone(buzzer, 400, 1000);
   
  randomSeed(analogRead(0));
 
}//end setup()

void loop() {
  // put your main code here, to run repeatedly:
 fairStart();
 
  //Player 1

  if (digitalRead(p1AtStart)== LOW ){
    digitalWrite (p1GoHome, LOW);
    digitalWrite (p1Start, HIGH);
    digitalWrite (p1Won,    LOW);
    p1PlayingGame = 1;
   
  }// end if()
  
 if(digitalRead (p1OnWire)== LOW){
    digitalWrite (p1GoHome, HIGH);
    digitalWrite (p1Start,  LOW);
    digitalWrite (p1Won,    LOW);
    p1PlayingGame = 0;
    tone(buzzer, 100,350);
  }//end if()

  if(digitalRead(p1AtEnd)== LOW && p1PlayingGame == 1 ){
  digitalWrite (p1GoHome, LOW);
  digitalWrite (p1Start,  LOW);
  digitalWrite (p1Won,   HIGH);

  p1PlayingGame = 0;
   
  for (int thisNote = 0; thisNote < notes * 2; thisNote = thisNote + 2) {
    // calculates the duration of each note
    divider = melody[thisNote + 1];
    if (divider > 0) {
      // regular note, just proceed
      noteDuration = (wholenote) / divider;
    } else if (divider < 0) {
      // dotted notes are represented with negative durations!!
      noteDuration = (wholenote) / abs(divider);
      noteDuration *= 1.5; // increases the duration in half for dotted notes
    }

    // we only play the note for 90% of the duration, leaving 10% as a pause
    tone(buzzer, melody[thisNote], noteDuration * 0.9);

    // Wait for the specief duration before playing the next note.
    delay(noteDuration);

    // stop the waveform generation before the next note.
    noTone(buzzer);
  }
  p1Winner = 1;
  lightShow = 1;
  for(int x = 0; x<10; x++){
   PORTB = B111000;
  delay(100);
  PORTB = B000000;
  delay(100); 
  }// end for

  while(lightShow == 1){
  PORTB = random(1,63);
  delay(100);
  }//end while()
 }//end if()

  //Player 2

  if (digitalRead(p2AtStart)== LOW ){
    digitalWrite (p2GoHome, LOW);
    digitalWrite (p2Start, HIGH);
    digitalWrite (p2Won,    LOW);
    p2PlayingGame = 1;
  }// end if()

  if(digitalRead (p2OnWire)== LOW) {
    digitalWrite (p2GoHome, HIGH);
    digitalWrite (p2Start,  LOW);
    digitalWrite (p2Won,    LOW);
    p2PlayingGame = 0;
    tone(buzzer, 100, 350);
  }//end if()

  if(digitalRead(p2AtEnd)== LOW && p2PlayingGame == 1 ){
  digitalWrite (p2GoHome, LOW);
  digitalWrite (p2Start,  LOW);
  digitalWrite (p2Won,   HIGH);
  p2PlayingGame = 0;
 for (int thisNote = 0; thisNote < notes * 2; thisNote = thisNote + 2) {

    // calculates the duration of each note
    divider = melody[thisNote + 1];
    if (divider > 0) {
      // regular note, just proceed
      noteDuration = (wholenote) / divider;
    } else if (divider < 0) {
      // dotted notes are represented with negative durations!!
      noteDuration = (wholenote) / abs(divider);
      noteDuration *= 1.5; // increases the duration in half for dotted notes
    }

    // we only play the note for 90% of the duration, leaving 10% as a pause
    tone(buzzer, melody[thisNote], noteDuration * 0.9);

    // Wait for the specief duration before playing the next note.
    delay(noteDuration);

    // stop the waveform generation before the next note.
    noTone(buzzer);
  }
  for(int x = 0; x<10; x++){
  PORTB = B111000;
  delay(100);
  PORTB = B000000;
  delay(100); 
  }// end for
  p2Winner = 1;
  lightShow = 1;
  while(lightShow == 1){
  PORTB = random(1,63);
  delay(100);
  }// end while()
}//end if ()

 }// end loop()

void fairStart(){
  while(startTheGame == 0){
    while (digitalRead(p1AtStart) !=0 || digitalRead(p2AtStart) !=0){
      if(digitalRead(p1AtStart) !=0){
      digitalWrite(p1GoHome, HIGH);
      }else{
      digitalWrite(p1GoHome, LOW);
      }//end if()
    if(digitalRead(p2AtStart) !=0){
      digitalWrite(p2GoHome, HIGH);
      }else{
      digitalWrite(p2GoHome, LOW);
      }//end if()
    }// end while()

    tone(buzzer, 900, 1000);
    delay(1000);
    tone(buzzer, 500, 1000);
    delay(1000);
    tone(buzzer, 700,  900);
    delay((random(1, 5)* 1000));
    tone(buzzer, 1000, 1000);

    if(digitalRead(p1AtStart)== 0 && digitalRead(p2AtStart)== 0){
    startTheGame = 1;
    p1Winner = 0;
    p2Winner = 0;
    }else{
    startTheGame = 0;
    }
  }
}// end fairStart()
  

