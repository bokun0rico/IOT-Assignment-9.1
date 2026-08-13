/*
Name: Eloy Fernandez
Date: 08/13/26
Email: efernandez80322@uat.edu
Description: 
*/

#include <WiFi.h>
#include <Arduino.h>
#include <M5Core2.h>
#include <Firebase_ESP_Client.h>
// Provide the token generation for process info
#include "addons/TokenHelper.h"
// Provide the RTDB payload printing info and other helper functions 
#include "addons/RTDBHelper.h"
#include "secrets.h"

// Define the API key
#define API_KEY "AIzaSyCkJmnW2LAupYJasVcGR-mQquBwIeHr7ME"
// Define the database URL
#define DATABASE_URL "https://csc230-firebase-lab-9-default-rtdb.firebaseio.com/"

// define firebase Data object
FirebaseData fbdo; 
FirebaseAuth auth; 
FirebaseConfig config; 


char ssid[] = SECRET_SSID; 
char pass[] = SECRET_PASS;
unsigned long sendDataPrevMillis = 0; 
unsigned long count = 0; 
bool signupOK = false; 

void setup() {
  Serial.begin(115200); 
  M5.begin();
  M5.Lcd.setTextSize(2);
  WiFi.begin(ssid, pass); 
  Serial.println("Connecting to WiFi"); 
  while(WiFi.status() != WL_CONNECTED){
    Serial.print(".");
    delay(300);
  }
  Serial.println("Connected to IP: "); 
  Serial.println(WiFi.localIP());

  // Assign the API key
  config.api_key = API_KEY;
  // Assign the RTDB URL 
  config.database_url = DATABASE_URL; 
  // Checks if the firebase signup worked properly
  if(Firebase.signUp(&config, &auth, "", "")){
    Serial.println("OK");
    signupOK = true; 
  }
  // Prints error message if the firebase signup failed 
  else{
    Serial.printf("%s\n", config.signer.signupError.message.c_str());
  }

  // Assigns callback function for long running token generation task
  config.token_status_callback = tokenStatusCallback; 
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
  Serial.println("--- Setup Complete ---");
}

void loop() {
  if(Firebase.ready() && (millis() - sendDataPrevMillis > 10000 || sendDataPrevMillis == 0)){
    sendDataPrevMillis = millis();

    if(Firebase.RTDB.pushInt(&fbdo, "/test/counter", count)){
      Serial.println("Data sent successfully!");
      Serial.print("Path: ");
      Serial.println(fbdo.dataPath());
      Serial.print("Value: ");
      Serial.println(count);
      M5.Lcd.fillScreen(BLACK);
      M5.Lcd.setCursor(10,10);
      M5.Lcd.print("Count Uploaded: " + String(count));
      count++; 
    }
    else{
      Serial.println("Failed to send data");
      Serial.println(fbdo.errorReason());
    }
  }
}
