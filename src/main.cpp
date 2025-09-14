#include <Arduino.h>
#include <WiFi.h>
#include <FirebaseESP32.h>
#include <AceButton.h>
using namespace ace_button;

//WiFi credentials
const char* ssid = "";
const char* password = "";

//Firebase credentials
#define API_KEY ""
#define DATABASE_URL ""
#define USER_EMAIL ""
#define USER_PASSWORD ""

//Led pin
#define LED_PIN_1 23
#define LED_PIN_2 19
#define LED_PIN_3 18
#define LED_PIN_4 5

//Button pin
#define BUTTON_PIN_1 13
#define BUTTON_PIN_2 12
#define BUTTON_PIN_3 14
#define BUTTON_PIN_4 27

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

AceButton button1(BUTTON_PIN_1);
AceButton button2(BUTTON_PIN_2);
AceButton button3(BUTTON_PIN_3);
AceButton button4(BUTTON_PIN_4);

void handleEvent(AceButton* button, uint8_t eventType, uint8_t /* buttonState */){
  int id = button->getPin();
  bool relayState = false;

  switch (id) {
    case BUTTON_PIN_1:
      if (eventType == AceButton::kEventPressed) {
        Serial.println("Button 1 pressed!");
        relayState = true;
        //digitalWrite(LED_PIN_1, LOW);  // Turn ON
      } else if (eventType == AceButton::kEventReleased) {
        Serial.println("Button 1 released!");
        relayState = false;
        //digitalWrite(LED_PIN_1, HIGH);  // Turn OFF
      }
      
      if (Firebase.setBool(fbdo, "/led1/state", relayState)) {
        Serial.println("Firebase write successful");
      } else {
        Serial.printf("Firebase write failed: %s\n", fbdo.errorReason().c_str());
      }
      break;

    /*case BUTTON_PIN_2:
      Serial.println("Button 2 pressed!");
      relayState = (eventType == AceButton::kEventPressed);
      digitalWrite(LED_PIN_2, relayState ? LOW : HIGH);
      if (Firebase.setBool(fbdo, "/led2/state", relayState)) {
        Serial.println("Firebase write successful2");
      } else {
        Serial.printf("Firebase write failed: %s\n", fbdo.errorReason().c_str());
      }
      break;

    case BUTTON_PIN_3:
      Serial.println("Button 3 pressed!");
      relayState = (eventType == AceButton::kEventPressed);
      digitalWrite(LED_PIN_3, relayState ? LOW : HIGH);
      if (Firebase.setBool(fbdo, "/led3/state", relayState)) {
        Serial.println("Firebase write successful3");
      } else {
        Serial.printf("Firebase write failed: %s\n", fbdo.errorReason().c_str());
      }
      break;

    case BUTTON_PIN_4:
      Serial.println("Button 4 pressed!");
      relayState = (eventType == AceButton::kEventPressed);
      digitalWrite(LED_PIN_4, relayState ? LOW : HIGH);
      if (Firebase.setBool(fbdo, "/led4/state", relayState)) {
        Serial.println("Firebase write successful4");
      } else {
        Serial.printf("Firebase write failed: %s\n", fbdo.errorReason().c_str());
      }
      break;*/

    default:
      break;
  }
}

void setup() {
  Serial.begin(115200); 
  
  // Initialize pins
  pinMode(LED_PIN_1, OUTPUT);
  pinMode(LED_PIN_2, OUTPUT);
  pinMode(LED_PIN_3, OUTPUT);
  pinMode(LED_PIN_4, OUTPUT);

  digitalWrite(LED_PIN_1, HIGH);
  digitalWrite(LED_PIN_2, HIGH);
  digitalWrite(LED_PIN_3, HIGH);
  digitalWrite(LED_PIN_4, HIGH);

  // Initialize Buttons
  pinMode(BUTTON_PIN_1, INPUT_PULLUP);
  button1.init(BUTTON_PIN_1, LOW, 0); // Using FALLING edge
  button2.init(BUTTON_PIN_2, HIGH, CHANGE); // Using CHANGE edge
  button3.init(BUTTON_PIN_3, HIGH, CHANGE);
  button4.init(BUTTON_PIN_4, HIGH, CHANGE);

  // Configure buttons
  ButtonConfig* buttonConfig = button1.getButtonConfig();
  buttonConfig->setEventHandler(handleEvent);

  buttonConfig = button2.getButtonConfig();
  buttonConfig->setEventHandler(handleEvent);
  
  buttonConfig = button3.getButtonConfig();
  buttonConfig->setEventHandler(handleEvent);
  
  buttonConfig = button4.getButtonConfig();
  buttonConfig->setEventHandler(handleEvent);

  // Connect to WiFi
  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(300);
  }
  Serial.printf("\nConnected with IP: %s\n", WiFi.localIP().toString().c_str());

  // Configure Firebase
  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;
  auth.user.email = USER_EMAIL;
  auth.user.password = USER_PASSWORD;

  Serial.println("Connecting to Firebase...");
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  // Wait for Firebase connection
  while (!Firebase.ready()) {
    Serial.print(".");
    delay(300);
  }
  Serial.println("\nFirebase connected!");
}


//main loop
void loop() {
  // reconect if wifi is disconnected
  if (WiFi.status() != WL_CONNECTED) {
    Serial.print("Reconnecting to WiFi");
    while (WiFi.status() != WL_CONNECTED) {
      Serial.print(".");
      delay(300);
    }
    Serial.printf("\nReconnected with IP: %s\n", WiFi.localIP().toString().c_str());

    // reconect to firebase
    Serial.println("Checking Firebase connection...");
    if (Firebase.ready()) {
      Serial.println("Firebase connected");
    } else {
      Serial.println("Firebase connection failed");
      Serial.printf("Reason: %s\n", fbdo.errorReason().c_str());
    }
  }

  //get data from firebase
  if(Firebase.ready()){
    if(Firebase.getBool(fbdo, "/led1/state")) {
      bool led1State = fbdo.boolData();
      digitalWrite(LED_PIN_1, led1State ? LOW : HIGH);
    }
  }

  // Check buttons
  button1.check();
  button2.check();
  button3.check();
  button4.check();
  delay(10); // Small delay to avoid bouncing issues
}