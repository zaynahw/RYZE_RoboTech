#include "BLEDevice.h"
#include "BLEServer.h"
#include "BLEUtils.h"
#include "BLE2902.h"
#include <ESP32Servo.h>
#include <cfloat>
#include "config.h"
#include "motors.h"
#include "ultrasonic.h"
#include "ir.h"




// Define on or off
bool on = false;

// Define PWM frequency and resolution
const int freq = 5000;
const int resolution = 8;

// Define the Bluetooth device name
const char *bleName = "RYZE";

// Define the received text and the time of the last message
String receivedText = "";
unsigned long lastMessageTime = 0;

// Define number of white/shiny objects found
int count = 0;

// Define the UUIDs of the service and characteristics
#define SERVICE_UUID           "b5e92c1f-eccf-463f-a7af-788e7f68bc31"
#define CHARACTERISTIC_UUID_RX "277a69d6-df0e-454e-b5fa-f4ab441ad3f2"
#define CHARACTERISTIC_UUID_TX "fe570817-9a69-4f09-956b-1d17b9208209"

// Define the Bluetooth characteristic
BLECharacteristic *pCharacteristic;

void setup() {
  Serial.begin(9600);
  initMotors();
  initUltrasonic();
  setupBLE();                // Initialize the Bluetooth BLE
  initIr();
}

void loop() {
  // When the received text is not empty and the time since the last message is over 1 second
  // Send a notification and print the received text
  if (receivedText.length() > 0 && millis() - lastMessageTime > 500) {
    Serial.print("Received message: ");
    Serial.println(receivedText);
    pCharacteristic->setValue(receivedText.c_str());
    pCharacteristic->notify();
    receivedText = "";
  }

  //Read data from the serial port and send it to BLE characteristic
  // if (Serial.available() > 0) {
  //   String str = Serial.readStringUntil('\n');
  //   const char *newValue = str.c_str();
  //   pCharacteristic->setValue(newValue);
  //   pCharacteristic->notify();
  // }


  if (on) {
    // long angle = findClosestAngle();
    // goTowardClosest(angle);
    // bool isBlack = getBlack();
    // delay(500);
    // if (isBlack) {
    //     Serial.println("Black object");
    //     String msg = String("Black");
    //     pCharacteristic->setValue(msg.c_str());
    //     pCharacteristic->notify();
    // } else {
    //     count++;
    //     String msg = "White " + String(count);
    //     pCharacteristic->setValue(msg.c_str());
    //     pCharacteristic->notify();
    //     stopMotors();

    // 1. SCAN: Find where the object is
    long rewindTime = findClosestAngle();

    // 2. APPROACH: Turn back to it and drive close
    // Only go if we found a valid time (rewindTime > 0)
    if (rewindTime > 0) {
      goTowardClosest(rewindTime);
      
    // 3. DETECT: Drive slow and check IR timing
      bool isBlack = checkColorByTiming();

      if (isBlack) {
        Serial.println("Black object detected");
        pCharacteristic->setValue("Black");
        pCharacteristic->notify();
      } else {
        Serial.println("White object detected");
        count++;
        String msg = String(count);
        pCharacteristic->setValue(msg.c_str());
        pCharacteristic->notify();
      }
  }
  } else if (!on) {
    stopMotors();
  }
  delay(500);
  digitalWrite(2, LOW);
}

// // spin 360 to find closest distance using ultrasonic
// long findClosestAngle(){
//     float closest = FLT_MAX;

//     long starttime = millis();
//     long endtime = starttime;
//     long closesttime = millis();
//     turnRight(120);

//     while ((endtime - starttime) <= SCAN_TIME * 1000) // do this loop for up to SCAN_TIME
//     {
//         if(!on) {
//             return 0;
//         }
//         float val = readUltrasonic();
//         if (val < closest) {
//             closest = val;
//             closesttime = millis();
//         }
//         endtime = millis();
//     }

//     stopMotors();
//     String msg = String("Stopped scanning: ");
//     pCharacteristic->setValue(msg.c_str());
//     pCharacteristic->notify();
//     return (closesttime - starttime); //# of millis to turn to 
// }

// void goTowardClosest(long angle){
//     turnRight(120);

//     long starttime = millis();
//     long endtime = starttime;
//     while (millis() - starttime <= angle) {
//         if (!on) return;
//         delay(1);   // VERY important
//     }


//     float distanceCm = readUltrasonic();
//     while (distanceCm > DANGER_DISTANCE) {
//         if(!on) {
//             return;
//         }

//         distanceCm = readUltrasonic();
//         if (distanceCm > SAFE_DISTANCE) {
//             moveForward(180);
//         } else if (distanceCm < SAFE_DISTANCE && distanceCm > DANGER_DISTANCE) {
//             moveForward(90);
//         }
//     }
//     stopMotors();
//     // go forward until stopping
// }

// Scans Right, but returns the time needed to turn LEFT to get back to the object
long findClosestAngle() {
  float closestDist = FLT_MAX;
  long scanDuration = SCAN_TIME_SEC * 1000;

  long starttime = millis();
  long closestTimestamp = starttime; // Default to start

  turnRight(TURN_SPEED);

  while ((millis() - starttime) <= scanDuration) {
    if (!on) { stopMotors(); return 0; }
    
    float val = readUltrasonic();
    
    // Ignore 0.0 readings (sensor error) and find min distance
    if (val > 0 && val < closestDist) {
      closestDist = val;
      closestTimestamp = millis();
    }
  }
  stopMotors();

  // CALCULATE REWIND: Total Time - Time when object was seen
  // Example: Scanned 3000ms. Object seen at 1000ms. 
  // We are currently at 3000ms. We need to go back 2000ms.
  return (millis() - starttime) - (closestTimestamp - starttime);
}

void goTowardClosest(long rewindTime) {
  // Turn LEFT (Rewind) to face the object
  turnLeft(TURN_SPEED);

  long startTurn = millis();
  while (millis() - startTurn <= rewindTime) {
    if (!on) { stopMotors(); return; }
  }
  stopMotors();
  delay(200); // Stabilize

  // Drive forward until DANGER_DISTANCE
  float distanceCm = readUltrasonic();
  
  // Timeout safety (prevent infinite loop if sensor fails)
  long driveStart = millis();

  while (distanceCm > DANGER_DISTANCE) {
    if (!on || (millis() - driveStart > 5000)) { stopMotors(); return; }

    distanceCm = readUltrasonic();
    
    if (distanceCm > SAFE_DISTANCE) {
      moveForward(FAST_SPEED);
    } else {
      moveForward(SLOW_SPEED); // Slow down near target
    }
  }
  stopMotors();
}

// Drive forward slowly and time how long it takes for the IR sensor to trigger
bool checkColorByTiming() {
  long startTime = millis();
  
  // Start creeping forward
  moveForward(SLOW_SPEED);

  // Loop until timeout or sensor triggers
  while (millis() - startTime < IR_TIMEOUT) {
    if (!on) { stopMotors(); return false; }

    // Check user's getBlack logic (returns true on LOW/Reflection)
    if (getBlack()) {
      // Sensor triggered!
      stopMotors();
      
      long reactionTime = millis() - startTime;
      
      // LOGIC: 
      // White reflects well -> Triggers fast (Low Reaction Time)
      // Black reflects poorly -> Triggers slow or never
      
      if (reactionTime < 500) { 
        // Triggered immediately = White
        return false; 
      } else {
        // Triggered but took a while (maybe gray/far black) = Black
        return true;
      }
    }
  }
}
// Define the BLE server callbacks
class MyServerCallbacks : public BLEServerCallbacks {
  // Print the connection message when a client is connected
  void onConnect(BLEServer *pServer) {
    Serial.println("Connected");
  }
  // Print the disconnection message when a client is disconnected
  void onDisconnect(BLEServer *pServer) {
    Serial.println("Disconnected");

    // IMPORTANT: restart advertising so clients can reconnect
    pServer->getAdvertising()->start();
    Serial.println("Restarted advertising");
  }
};

// Define the BLE characteristic callbacks
class MyCharacteristicCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *pCharacteristic) {
    std::string value = std::string(pCharacteristic->getValue().c_str());
    if (value == "o") { // important part!
      on = true;
    } else if (value == "f") {
      on = false;
    }

    // delay(15);
  }
};

// Initialize the Bluetooth BLE
void setupBLE() {
  BLEDevice::init(bleName);                        // Initialize the BLE device
  BLEServer *pServer = BLEDevice::createServer();  // Create the BLE server
  // Print the error message if the BLE server creation fails
  if (pServer == nullptr) {
    Serial.println("Error creating BLE server");
    return;
  }
  pServer->setCallbacks(new MyServerCallbacks());  // Set the BLE server callbacks

  // Create the BLE service
  BLEService *pService = pServer->createService(SERVICE_UUID);
  // Print the error message if the BLE service creation fails
  if (pService == nullptr) {
    Serial.println("Error creating BLE service");
    return;
  }
  // Create the BLE characteristic for sending notifications
  pCharacteristic = pService->createCharacteristic(CHARACTERISTIC_UUID_TX, BLECharacteristic::PROPERTY_NOTIFY);
  pCharacteristic->addDescriptor(new BLE2902());  // Add the descriptor
  // Create the BLE characteristic for receiving data
  BLECharacteristic *pCharacteristicRX = pService->createCharacteristic(CHARACTERISTIC_UUID_RX, BLECharacteristic::PROPERTY_WRITE);
  pCharacteristicRX->setCallbacks(new MyCharacteristicCallbacks());  // Set the BLE characteristic callbacks
  pService->start();                                                 // Start the BLE service
  pServer->getAdvertising()->start();                                // Start advertising
  Serial.println("Waiting for a client connection...");              // Wait for a client connection
}
