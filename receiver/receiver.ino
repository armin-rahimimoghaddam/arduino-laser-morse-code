int ldrPin = 10;
int buzzerPin = 8;

bool rxStarted = false;

char recentPulses[4] = {'\0','\0','\0','\0'};

bool lightState=false;
unsigned long lightStartTime=0;

unsigned long dotDashThreshold=600;

unsigned long letterGap=1500;

unsigned long controlGuardTime=1800;
unsigned long controlGuardUntil=0;

String currentSymbol="";
String decodedMessage="";

unsigned long lastEventTime=0;

void setup(){
  pinMode(ldrPin,INPUT);
  pinMode(buzzerPin,OUTPUT); digitalWrite(buzzerPin,LOW);
  Serial.begin(9600);
}

// ===============================
void beepDot(){ tone(buzzerPin,1000,120); delay(180);}
void beepDash(){ tone(buzzerPin,1000,350); delay(420);}
void playMorseSound(String code){ for(int i=0;i<code.length();i++){ if(code[i]=='.') beepDot(); else if(code[i]=='-') beepDash(); }}

// ===============================
void pushRecent(char p){ recentPulses[0]=recentPulses[1]; recentPulses[1]=recentPulses[2]; recentPulses[2]=recentPulses[3]; recentPulses[3]=p;}
bool lastFourAre(char p){ return recentPulses[0]==p && recentPulses[1]==p && recentPulses[2]==p && recentPulses[3]==p;}
void clearRecent(){ for(int i=0;i<4;i++) recentPulses[i]='\0';}

// ===============================
char decodeMorse(String code){
  if(code==".-") return 'A'; if(code=="-...") return 'B'; if(code=="-.-.") return 'C'; if(code=="-..") return 'D';
  if(code==".") return 'E'; if(code=="..-.") return 'F'; if(code=="--.") return 'G'; if(code=="....") return 'H';
  if(code=="..") return 'I'; if(code==".---") return 'J'; if(code=="-.-") return 'K'; if(code==".-..") return 'L';
  if(code=="--") return 'M'; if(code=="-.") return 'N'; if(code=="---") return 'O'; if(code==".--.") return 'P';
  if(code=="--.-") return 'Q'; if(code==".-.") return 'R'; if(code=="...") return 'S'; if(code=="-") return 'T';
  if(code=="..-") return 'U'; if(code=="...-") return 'V'; if(code==".--") return 'W'; if(code=="-..-") return 'X';
  if(code=="-.--") return 'Y'; if(code=="--..") return 'Z';

  if(code=="-----") return '0'; if(code==".----") return '1'; if(code=="..---") return '2'; if(code=="...--") return '3';
  if(code=="....-") return '4'; if(code==".....") return '5'; if(code=="-....") return '6'; if(code=="--...") return '7';
  if(code=="---..") return '8'; if(code=="----.") return '9';

  if(code==".-.-") return ' '; // SPACE

  return '?';
}

// ===============================
void finalizeLetter(){
  if(currentSymbol.length()==0) return;

  char decodedChar = decodeMorse(currentSymbol);
  if(decodedChar==' '){
    decodedMessage += " ";
    Serial.println("SPACE");
    Serial.print("TEXT: "); Serial.println(decodedMessage);
    currentSymbol="";
    return;
  }

  decodedMessage += decodedChar;
  Serial.print("LETTER: "); Serial.print(currentSymbol); Serial.print(" -> "); Serial.println(decodedChar);
  Serial.print("TEXT: "); Serial.println(decodedMessage);
  playMorseSound(currentSymbol);
  currentSymbol="";
}

// ===============================
void handlePulse(char pulseType){
  if(millis() < controlGuardUntil) return;

  pushRecent(pulseType);

  if(!rxStarted){
    if(lastFourAre('.')){
      rxStarted=true;
      decodedMessage="";
      currentSymbol="";
      clearRecent();
      Serial.println("START");
      controlGuardUntil = millis() + controlGuardTime;
      lastEventTime = controlGuardUntil;
      return;
    }
    return;
  }

  currentSymbol += pulseType;

  if(currentSymbol=="----"){
    currentSymbol="";
    rxStarted=false;
    clearRecent();
    Serial.println("STOP");
    Serial.print("FINAL TEXT: "); Serial.println(decodedMessage);
    controlGuardUntil = millis() + controlGuardTime;
    lastEventTime = controlGuardUntil;
    return;
  }

  lastEventTime = millis();
}

// ===============================
void checkLightSignal(){
  if(millis() < controlGuardUntil){ lightState=false; return; }

  int value = digitalRead(ldrPin);
  if(value==0 && !lightState){ lightState=true; lightStartTime=millis(); }
  if(value==1 && lightState){
    lightState=false;
    unsigned long duration = millis() - lightStartTime;
    char pulseType = (duration<dotDashThreshold)?'.':'-';
    handlePulse(pulseType);
  }
}

// ===============================
void checkLetterGap(){
  if(!rxStarted) return;
  if(lightState) return;
  if(millis() < controlGuardUntil) return;

  unsigned long gap = millis() - lastEventTime;
  if(currentSymbol.length()>0 && gap>=letterGap) finalizeLetter();
}

void loop(){
  checkLightSignal();
  checkLetterGap();
}
