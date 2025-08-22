// Blynk Credentials
#define BLYNK_TEMPLATE_ID "TMPL2a0aiZHq5"
#define BLYNK_TEMPLATE_NAME "ADC"
#define BLYNK_AUTH_TOKEN "mdnW9nL1ZxqB06zUiPiHnbXwbyKeLvzI"

#ifdef ESP32
  #include <WiFi.h>
  #include <BlynkSimpleEsp32.h>
  #define POT_PIN   35
  #define MAX_ADC_VALUE   4095
#elif defined(ESP8266)
  #include <ESP8266WiFi.h>
  #include <BlynkSimpleEsp8266.h>
  #define POT_PIN   A0
  #define MAX_ADC_VALUE   1023
#else
  #error "Unsupported board! Use ESP32 or ESP8266."
#endif


// Wi-Fi Credentials
#define WIFI_SSID   "2001"
#define WIFI_PASS   "19821968"

BlynkTimer timer;

void sendPotValue() {
  static int lastPotVal = -1;

  int potValue = analogRead(POT_PIN);                     
  int potPercent = map(potValue, 0, MAX_ADC_VALUE, 0, 100);
  // Send reading if it chnaged by +-2 of the last reading
  if (abs(potPercent - lastPotVal) >= 2) {
    Blynk.virtualWrite(V0, potPercent);
    lastPotVal = potPercent;
  }
}

void setup() {
  Blynk.begin(BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASS);
  timer.setInterval(500, sendPotValue);   // every 0.5 second -> Call the sendPotValue()
}

void loop() {
  Blynk.run();
  timer.run();
}
