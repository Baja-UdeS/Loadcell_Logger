#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <stdio.h>
#include "SD.h"
#include "calibration_values.h"
#include "HX711.h"

#define FILENAME "LC"
#define SD_CS 10

#define SAMPLE_RATE 1  // Sample rate in milliseconds

#define BUTTON1_PIN A0 //LEFT MIDDLE
#define BUTTON2_PIN A1 //LEFT BOTTOM
#define BUTTON3_PIN A2 //LEFT TOP
#define BUTTON4_PIN A3 //RIGHT MIDDLE
#define BUTTON5_PIN A6 //RIGHT BOTTOM

// HX711 Loadcell
#define LOADCELL_DOUT_PIN 8
#define LOADCELL_SCK_PIN 9

HX711 scale;

unsigned long sample_timer = 0;
unsigned long record_timer = 0;

File myFile;
int fileNumber = 0;
char formattedi[4];

// Values
float rawValue, newtonValue;

// Rocker switch state tracking
bool isLogging = false;
bool lastSwitchState = HIGH;  // HIGH = OFF, LOW = ON

void setup() 
{
  Serial.begin(115200);

  if (!SD.begin(SD_CS)) {
    Serial.println("initialization failed!");
    while (1);
  }
  Serial.println("SD card initialized.");
  
  // Initialize HX711 loadcell
  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);
  Serial.println("HX711 initialized.");
  
  // Set the calibration scale factor from calibration_values.h
  scale.set_scale(SCALING_FACTOR);
  Serial.println("Scale factor set.");
  
  // Set the offset from calibration_values.h
  scale.set_offset(SCALE_OFFSET);
  Serial.println("Offset set.");

  pinMode(BUTTON1_PIN, INPUT_PULLUP);
  pinMode(BUTTON2_PIN, INPUT);
  pinMode(BUTTON3_PIN, INPUT);
  pinMode(BUTTON4_PIN, INPUT);
  pinMode(BUTTON5_PIN, INPUT);

  sample_timer = millis();

  scale.tare(); // Reset the scale to 0
  Serial.println("Scale tared.");

  Serial.println("Setup complete.");
}

void loop() 
{
  bool currentSwitchState = digitalRead(BUTTON1_PIN);
  
  // Switch turned ON (HIGH -> LOW transition)
  if (currentSwitchState == LOW && lastSwitchState == HIGH && !isLogging)
  {
    // Create new file with incremented number
    sprintf(formattedi, "%03d", fileNumber);
    while(SD.exists(String(FILENAME) + String(formattedi) + ".csv")){
      fileNumber++;
      sprintf(formattedi, "%03d", fileNumber);
    }
    String filename = String(FILENAME) + String(formattedi) + ".csv";
    Serial.println("Creating: " + filename);
    myFile = SD.open(filename, FILE_WRITE);
    
    if (myFile) {
      Serial.println("Successfully opened " + filename);
      myFile.println("Time(ms),Weight(g), Force(N)"); // Write header
      Serial.println("Header written. Logging started.");
      isLogging = true;
      record_timer = millis();
      sample_timer = millis();
    } else {
      Serial.println("ERROR: Failed to open " + filename);
    }
  }
  
  // Switch is ON and we are logging
  if (currentSwitchState == LOW && isLogging)
  {
    if (millis() - sample_timer >= SAMPLE_RATE) {
      sample_timer = millis();
      
      // Check if loadcell is ready
     // if (scale.is_ready()) {
        // Read raw value
        //rawValue = scale.read();
        
        // Get calibrated value in newtons using get_units()
        newtonValue = scale.get_units(1);
        
        // Write to SD card
        myFile.println(String(millis() - record_timer) + "," + String(newtonValue, 0) + "," + String((newtonValue/1000*9.81), 3));
      //} else {
      //  Serial.println("Loadcell not ready");
      //}
    }
  }
  
  // Switch turned OFF (LOW -> HIGH transition)
  if (currentSwitchState == HIGH && lastSwitchState == LOW && isLogging)
  {
    myFile.close();
    isLogging = false;
    Serial.println("Logging stopped. File saved.");
  }
  
  lastSwitchState = currentSwitchState;
}
