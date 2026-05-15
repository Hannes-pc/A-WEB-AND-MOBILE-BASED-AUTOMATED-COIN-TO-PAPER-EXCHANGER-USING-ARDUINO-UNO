
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>
#include <Servo.h>

Servo myservo; 

int pos = 0;  
int counter=0;
const int buttonPin1 = 12;     // the number of the pushbutton pin
const int buttonPin2 = 11;     // the number of the pushbutton pin

int buttoncoin1 = 0;         // variable for reading the pushbutton status
int buttoncoin2 = 0;         // variable for reading the pushbutton status
int creditcoin1=0;
int creditcoin2=0;

int creditcoin1a=0;
int creditcoin2a=0;
int creditcoin1ab=0;
int creditcoin2ab=0;
int totalcredit=0;

/////////////

String inputString = "";         // a String to hold incoming data
bool stringComplete = false;  // whether the string is complete

int amount = 0; // You can change this or get it from Serial input later

int bills[] = {1000, 500, 200, 50};
int coins[] = {20, 5, 1};
int coinen=10;

int deno1=0;
int deno5=0;
int deno20=0;
int deno50=0;
int deno200=0;
int deno500=0;
int deno1000=0;



int distribution[7]; // Store counts for each denomination
LiquidCrystal_I2C lcd(0x27,20,4);  // set the LCD address to 0x27 for a 16 chars and 2 line display

void setup() {
  
  
      
  pinMode(buttonPin1, INPUT_PULLUP);
  pinMode(buttonPin2, INPUT);
  Serial.begin(9600);
   lcd.init();                       
  lcd.backlight();   
  updatelcd(); 
  inputString.reserve(200);
delay(1000);

 myservo.attach(4); 
 myservo.write(90);
 delay(500);
 myservo.detach();
 myservo.attach(2); 
 myservo.write(90);
 delay(500);
 myservo.detach();
myservo.attach(3); 
 myservo.write(90);
 delay(500);
 myservo.detach();



 myservo.attach(5); 
 myservo.write(180);
 delay(500);
 myservo.detach();

 myservo.attach(6); 
 myservo.write(180);
 delay(500);
 myservo.detach();
 myservo.attach(7); 
 myservo.write(180);
 delay(500);
 myservo.detach();
 myservo.attach(8); 
 myservo.write(180);
 delay(500);
 myservo.detach();







 
  pinMode(coinen, OUTPUT);
    digitalWrite(coinen, HIGH);

  
}









void loop()
{
/*
  Serial.print("15,");
 Serial.print(deno1);Serial.print(",");
 Serial.print(deno5);Serial.print(",");
 Serial.print(deno20);Serial.print(",");
 Serial.print(deno50);Serial.print(",");
 Serial.print(deno200);Serial.print(",");
 Serial.print(deno500);Serial.print(",");
 Serial.print(deno1000);Serial.println("XI");

delay(3000);*/
delay(1);
counter++;
if (counter>3000)
{counter=0;
Serial.print(String(totalcredit)+"A"+String(deno1)+"A"+String(deno5));Serial.print("A"+String(deno20)+"A"+String(deno50)+"A"+String(deno200)+"A"+String(deno500)+"A"+String(deno1000)+"XI");

}

 buttoncoin1 = digitalRead(buttonPin1);
 buttoncoin2 = digitalRead(buttonPin2);

 if (buttoncoin2 == HIGH) {digitalWrite(coinen, LOW);
                           
dispense();
  
    updatelcd();  
  totalcredit=0;creditcoin1=0;amount=0;
      updatelcd();
  delay(20);
  digitalWrite(coinen, HIGH);
  }
 
 
  if (buttoncoin1 == LOW) {creditcoin1a=0;creditcoin1++; creditcoin1ab=1; delay(20);}
  if (buttoncoin1 == HIGH) {creditcoin1a++;
  if (creditcoin1a>150){
     if (creditcoin1ab==1){ 
     totalcredit=totalcredit+creditcoin1;
     amount=totalcredit;
      calculate();
                                 updatelcd();   
Serial.print(String(totalcredit)+"A"+String(deno1)+"A"+String(deno5));Serial.print("A"+String(deno20)+"A"+String(deno50)+"A"+String(deno200)+"A"+String(deno500)+"A"+String(deno1000)+"XI");

/*
                                 
 Serial.print(creditcoin1);Serial.print(",");
 Serial.print(deno1);Serial.print(",");
 Serial.print(deno5);Serial.print(",");
 Serial.print(deno20);Serial.print(",");
 Serial.print(deno50);Serial.print(",");
 Serial.print(deno200);Serial.print(",");
 Serial.print(deno500);Serial.print(",");
 Serial.print(deno1000);Serial.println("YI");
*/
                                 

                            creditcoin1ab=0;creditcoin1=0;
                  
                            }} 
}
  

   
  }




void updatelcd()

{
   
   lcd.setCursor(0,0);lcd.print("CREDITED COIN:      ");
   lcd.setCursor(15,0);lcd.print(totalcredit);
   lcd.setCursor(0,1);lcd.print("BILL BREAKDOWN:     ");
   
   lcd.setCursor(0,2);lcd.print("1000-  500-   200-  ");
 lcd.setCursor(5,2);lcd.print(deno1000);
 lcd.setCursor(11,2);lcd.print(deno500);
 lcd.setCursor(18,2);lcd.print(deno200);
 
   
   lcd.setCursor(0,3);lcd.print("50-   20-   5-  1-  ");

 lcd.setCursor(18,3);lcd.print(deno1);
 lcd.setCursor(14,3);lcd.print(deno5);
 lcd.setCursor(9,3);lcd.print(deno20);
 lcd.setCursor(3,3);lcd.print(deno50);
  }








void loop1() {
  if (stringComplete) {
    amount=inputString.toInt();
    Serial.println(inputString);

    calculate();
    inputString = "";
    stringComplete = false;
  }
}

void serialEvent() {
  while (Serial.available()) {
    char inChar = (char)Serial.read();
    inputString += inChar;
    if (inChar == '\n') {
      stringComplete = true;
    }
  }
}


void dispense()

{Serial.print(String(totalcredit)+"A"+String(deno1)+"A"+String(deno5));Serial.print("A"+String(deno20)+"A"+String(deno50)+"A"+String(deno200)+"A"+String(deno500)+"A"+String(deno1000)+"YI");

 for (int thisPin = 0; thisPin < deno1; thisPin++) {
   myservo.attach(4);  // attaches the servo on pin 9 to the servo object
   myservo.write(90);delay(1000);myservo.write(180);delay(1000);myservo.write(90);
 }
 
 myservo.detach();
 for (int thisPin = 0; thisPin < deno5; thisPin++) {
   myservo.attach(3);  // attaches the servo on pin 9 to the servo object
   myservo.write(90);delay(1000);myservo.write(180);delay(1000);myservo.write(90);
 }
myservo.detach();
 for (int thisPin = 0; thisPin < deno20; thisPin++) {
   myservo.attach(2);  // attaches the servo on pin 9 to the servo object
   myservo.write(90);delay(1000);myservo.write(180);delay(1000);myservo.write(90);
 }
myservo.detach();


//////////////////////////////////////////
/////paper bill
 for (int thisPin = 0; thisPin < deno50; thisPin++) {
 
myservo.attach(5);  // attaches the servo on pin 9 to the servo object
myservo.write(180);//wait
delay(1000);
  for (pos = 180; pos >= 100; pos -= 1) { // goes from 180 degrees to 0 degrees
    myservo.write(pos);              // tell servo to go to position in variable 'pos'
    delay(25);                       // waits 15 ms for the servo to reach the position
  }
myservo.write(100);//drop
  for (pos = 100; pos <= 180; pos += 1) { // goes from 0 degrees to 180 degrees
    // in steps of 1 degree
    myservo.write(pos);              // tell servo to go to position in variable 'pos'
    delay(25);                       // waits 15 ms for the servo to reach the position
  }
 }
 myservo.detach();
 for (int thisPin = 0; thisPin < deno200; thisPin++) {
 
myservo.attach(6);  // attaches the servo on pin 9 to the servo object
myservo.write(180);//wait
delay(1000);
  for (pos = 180; pos >= 100; pos -= 1) { // goes from 180 degrees to 0 degrees
    myservo.write(pos);              // tell servo to go to position in variable 'pos'
    delay(25);                       // waits 15 ms for the servo to reach the position
  }
myservo.write(100);//drop
  for (pos = 100; pos <= 180; pos += 1) { // goes from 0 degrees to 180 degrees
    // in steps of 1 degree
    myservo.write(pos);              // tell servo to go to position in variable 'pos'
    delay(25);                       // waits 15 ms for the servo to reach the position
  }
 }
myservo.detach();

 for (int thisPin = 0; thisPin < deno500; thisPin++) {
 
myservo.attach(7);  // attaches the servo on pin 9 to the servo object
myservo.write(180);//wait
delay(1000);
  for (pos = 180; pos >= 100; pos -= 1) { // goes from 180 degrees to 0 degrees
    myservo.write(pos);              // tell servo to go to position in variable 'pos'
    delay(25);                       // waits 15 ms for the servo to reach the position
  }
myservo.write(100);//drop
  for (pos = 100; pos <= 180; pos += 1) { // goes from 0 degrees to 180 degrees
    // in steps of 1 degree
    myservo.write(pos);              // tell servo to go to position in variable 'pos'
    delay(25);                       // waits 15 ms for the servo to reach the position
  }
 }
myservo.detach();
 for (int thisPin = 0; thisPin < deno1000; thisPin++) {
 
myservo.attach(8);  // attaches the servo on pin 9 to the servo object
myservo.write(180);//wait
delay(1000);
  for (pos = 180; pos >= 100; pos -= 1) { // goes from 180 degrees to 0 degrees
    myservo.write(pos);              // tell servo to go to position in variable 'pos'
    delay(25);                       // waits 15 ms for the servo to reach the position
  }
myservo.write(100);//drop
  for (pos = 100; pos <= 180; pos += 1) { // goes from 0 degrees to 180 degrees
    // in steps of 1 degree
    myservo.write(pos);              // tell servo to go to position in variable 'pos'
    delay(25);                       // waits 15 ms for the servo to reach the position
  }
 }
myservo.detach();






 
  
 deno1=0;
 deno5=0;
 deno20=0;
 deno50=0;
 deno200=0;
 deno500=0;
 deno1000=0;
} 




void calculate() {
 int remaining = amount;
  int index = 0;

  // Distribute bills
  for (int i = 0; i < 4; i++) {
    distribution[index] = remaining / bills[i];
    remaining = remaining % bills[i];
    index++;
  }

  // Distribute coins
  for (int i = 0; i < 3; i++) {
    distribution[index] = remaining / coins[i];
    remaining = remaining % coins[i];
    index++;
  }

  // Display result
  //Serial.println("Distribution Result:");
  index = 0;
 deno1=0;
 deno5=0;
 deno20=0;
 deno50=0;
 deno200=0;
 deno500=0;
 deno1000=0;
  for (int i = 0; i < 4; i++) {
    if (distribution[index] > 0) {
    if (bills[i]==1000){deno1000=distribution[index];}
    if (bills[i]==500){deno500=distribution[index];}
    if (bills[i]==200){deno200=distribution[index];}
    if (bills[i]==50){deno50=distribution[index];}
 
 
 
    
    }
    index++;
  }
  for (int i = 0; i < 3; i++) {
    if (distribution[index] > 0) {
    if (coins[i]==1){deno1=distribution[index];}
    if (coins[i]==5){deno5=distribution[index];}
    if (coins[i]==20){deno20=distribution[index];}
  
    }
    index++;
  }
  
  /*
 Serial.print("1:"); Serial.println(deno1);
  Serial.print("5:");Serial.println(deno5);
  Serial.print("20:");Serial.println(deno20);
 Serial.print("50:");Serial.println(deno50);
 Serial.print("200:");Serial.println(deno200);
 Serial.print("500:");Serial.println(deno500);
 Serial.print("1000:");Serial.println(deno1000);
  */
  }
