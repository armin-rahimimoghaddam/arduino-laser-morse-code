int piezoPin = A0;      // Piezo sensor
int laserPin = 5;        // Laser
int buzzerPin = 8;       // Transmitter buzzer

int threshold = 80;

bool knockActive = false;
bool groupActive = false;
int knockCount = 0;

unsigned long lastKnockTime = 0;
unsigned long debounceTime = 120;
unsigned long knockGroupGap = 450;

bool txEnabled = false;

String currentLetter = "";

unsigned long lastSymbolTime = 0;

unsigned long letterTimeout = 1250;  // End of letter

unsigned long dotTime = 300;
unsigned long dashTime = 900;
unsigned long gapTime = 250;

unsigned long controlGuardTime = 1800;

// ===============================
// Transmitter beeps
// ===============================
void beepLetterReady() {
  tone(buzzerPin, 1500, 100);
  delay(150);
}

void beepSpace() {
  tone(buzzerPin, 900, 350);
  delay(450);
}

// ===============================
// Laser transmission
// ===============================
void sendDot() { digitalWrite(laserPin,HIGH); delay(dotTime); digitalWrite(laserPin,LOW); delay(gapTime);}
void sendDash(){ digitalWrite(laserPin,HIGH); delay(dashTime); digitalWrite(laserPin,LOW); delay(gapTime);}
void sendStart(){ sendDot(); sendDot(); sendDot(); sendDot(); }   // START = ....
void sendStop() { sendDash(); sendDash(); sendDash(); sendDash(); } // STOP = ----
void sendSpace(){ sendDot(); sendDash(); sendDot(); sendDash(); }   // SPACE = .-.-

void sendMorseCode(String code){
  for(int i=0;i<code.length();i++){
    if(code[i]=='.') sendDot();
    else if(code[i]=='-') sendDash();
  }
}

// ===============================
// Send the buffered letter
// ===============================
void sendBufferedLetter() {
  if(currentLetter.length()==0) return;
  beepLetterReady();
  Serial.print("TX LETTER: "); Serial.println(currentLetter);
  sendMorseCode(currentLetter);
  currentLetter="";
}

// ===============================
// Process a group of knocks
// ===============================
void processKnockGroup(int count){
  // 4 knocks = START / STOP
  if(count==4){
    if(!txEnabled){
      txEnabled = true;
      currentLetter="";
      Serial.println("TX START");
      sendStart();
      delay(controlGuardTime);
    } else {
      if(currentLetter.length()>0){
        sendBufferedLetter();
        delay(letterTimeout+300);
      }
      Serial.println("TX STOP");
      sendStop();
      txEnabled=false;
      currentLetter="";
      delay(controlGuardTime);
    }
    return;
  }

  if(!txEnabled) return; // Ignore dots and dashes before START

  // 3 knocks = SPACE
  if(count==3){
    if(currentLetter.length()>0){
      sendBufferedLetter();
      delay(letterTimeout+300);
    }
    Serial.println("TX SPACE");
    beepSpace();
    sendSpace();
    delay(letterTimeout+300);
    return;
  }

  // 1 = DOT
  if(count==1){
    currentLetter += ".";
    lastSymbolTime=millis();
    Serial.print("BUFFER: "); Serial.println(currentLetter);
  }

  // 2 = DASH
  if(count==2){
    currentLetter += "-";
    lastSymbolTime=millis();
    Serial.print("BUFFER: "); Serial.println(currentLetter);
  }
}

// ===============================
// Read piezo input
// ===============================
void checkPiezoInput(){
  int value = analogRead(piezoPin);
  if(value>threshold && !knockActive){
    knockActive = true;
    if(millis()-lastKnockTime>debounceTime){
      if(knockCount<4) knockCount++;
      groupActive = true;
      lastKnockTime = millis();
    }
  }
  if(value<=threshold) knockActive=false;

  if(groupActive && millis()-lastKnockTime>knockGroupGap){
    processKnockGroup(knockCount);
    knockCount=0;
    groupActive=false;
  }
}

// ===============================
// End of letter
// ===============================
void checkLetterTimeout(){
  if(!txEnabled) return;
  if(currentLetter.length()>0 && millis()-lastSymbolTime>=letterTimeout){
    sendBufferedLetter();
  }
}

void setup(){
  pinMode(laserPin,OUTPUT); digitalWrite(laserPin,LOW);
  pinMode(buzzerPin,OUTPUT); digitalWrite(buzzerPin,LOW);
  Serial.begin(9600);
}

void loop(){
  checkPiezoInput();
  checkLetterTimeout();
}