//Include RTC libaries
  #include <Wire.h>
  #include <DS3231.h>

  //Declare clock
  DS3231 clock;
  RTCDateTime dt;

//define pins
#define stepPin 2 
#define dirPin 5
#define switchPinClosed 7
#define switchPinOpen 4

bool curtainsOpen = false;


//Code Structure Notes
//If the time is 8am and curtainsOpen = false curtains should open (or run curtain opening function)
//If the time is 9pm and curtainsOpen = true curtains should close
//

void setup() {
  //Declare clock
  Serial.begin(9600); //Starts the serial monitor
  clock.begin();
  //Set sketch compiling time
  clock.setDateTime( __DATE__ , __TIME__ );

  //Set thw two pins as Outputs for motor
  pinMode(stepPin,OUTPUT);
  pinMode(dirPin,OUTPUT);

  //Assign limit switch pins and use PULLUP instead of resistors
  pinMode(switchPinClosed,INPUT_PULLUP);
  pinMode(switchPinOpen,INPUT_PULLUP);
}

void loop() {

  dt = clock.getDateTime();

  Serial.print(dt.year);   Serial.print("-");
  Serial.print(dt.month);  Serial.print("-");
  Serial.print(dt.day);    Serial.print(" ");
  Serial.print(dt.hour);   Serial.print(":");
  Serial.print(dt.minute); Serial.print(":");
  Serial.print(dt.second); Serial.println(" ");
  delay(1000);

  if(dt.second == 5 && curtainsOpen == false){
  digitalWrite(dirPin,HIGH); //Enables the motor to move in a chosen direction HIGH = counterclockwise
  //Makes 200 pulses for making one full cycle rotation
  for(int x = 0; x < 9600; x++){
    if(digitalRead(switchPinOpen) == LOW){
      Serial.println("Open");
    break;
    }
    else{
    digitalWrite(stepPin,HIGH);
    delayMicroseconds(800); //Lower delay = higher speed of rotation
    digitalWrite(stepPin,LOW);
    delayMicroseconds(800);
  }
  }
  curtainsOpen = true;
  delay(2000); //Two second delay
  }

  if(dt.second == 30 && curtainsOpen == true){
  digitalWrite(dirPin,LOW); //Switch rotation direction to LOW = clockwise
  //Makes 400 pulses for making two full cycle rotations
  for(int x = 0; x < 9600; x++){
    if(digitalRead(switchPinClosed) == LOW){
      Serial.println("Closed");
      break;
    }
    else{
    digitalWrite(stepPin,HIGH);
    delayMicroseconds(800);
    digitalWrite(stepPin,LOW);
    delayMicroseconds(800);
  }
  }
  curtainsOpen = false;
  delay(2000);
}
}
