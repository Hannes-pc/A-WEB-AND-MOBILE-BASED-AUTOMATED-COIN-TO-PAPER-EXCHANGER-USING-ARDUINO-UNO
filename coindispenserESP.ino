#include <WiFiManager.h> // https://github.com/tzapu/WiFiManager
#include <HTTPClient.h>
#include <WiFiClient.h>
#include <WiFiMulti.h>

WiFiMulti WiFiMulti;
 int data1=0;

const int serverPort = 80;

WiFiClient client;
String inputString = "";         // a String to hold incoming data
bool stringComplete = false;
String inputString1 = ""; 

int count=0;

int send1=0;
void setup() {
  Serial.begin(9600);
      inputString.reserve(200);
 WiFiManager wm;

  
    bool res;
     res = wm.autoConnect("CTPEX","12345678"); // password protected ap

    if(!res) {
        Serial.println("Failed to connect");
        // 
    } 
    else {
           Serial.println("connected...yeey :)");
    }

}

void loop() {


  delay(1);

  while ( Serial.available()) {
    // get the new byte:
    char inChar = (char) Serial.read();
    // add it to the inputString:
   
    inputString += inChar;
  
    if (inChar == 'I') {


inputString1=inputString;
Serial.print(inputString1); Serial.println(data1);

readdata();
inputString="";

 
 data1=0;
inputString="";
 }
  }
  

  
}


void readdata(){
  

    WiFiClient client;

    HTTPClient http;
String web="http://cmmlmarketinggourmet.com/coincmd.php?a="+String(inputString1);

    
//inputString="haeraett";
    Serial.print("[HTTP] begin...\n");
    if (http.begin(client, web)) {  // HTTP


      Serial.print("[HTTP] GET...\n");
      // start connection and send HTTP header
      int httpCode = http.GET();

      // httpCode will be negative on error
      if (httpCode > 0) {
        // HTTP header has been send and Server response header has been handled
        Serial.printf("[HTTP] GET... code: %d\n", httpCode);

        // file found at server
        if (httpCode == HTTP_CODE_OK || httpCode == HTTP_CODE_MOVED_PERMANENTLY) {
        
          String payload = http.getString();
            Serial.print("data:");
        
        Serial.println(payload);

           ESP.restart();
        }
      } else {
        Serial.printf("[HTTP] GET... failed, error: %s\n", http.errorToString(httpCode).c_str());
        http.end();
      }

      http.end();
    } else {
      Serial.printf("[HTTP} Unable to connect\n");
        http.end();
    }
      
  }
