#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <WiFi.h>
#include <SinricPro.h>
#include <SinricProSwitch.h>

#define LDR_PIN 33
#define LED_PIN 2
#define LIMIAR 1000
#define WIFI_SSID   "Joyce"
#define WIFI_PASS   "13121989"
#define APP_KEY     "58830a16-c5ac-44b7-8b37-6a15f854b758"
#define APP_SECRET  "530c21ab-3ff9-4286-bbc8-8bf68274ab93-69dcf19d-978c-4f3e-ae0a-f91417bf2691"
#define DEVICE_ID   "69171a7c6ebb39d664b7e876"
Adafruit_SSD1306 display(128, 64, &Wire);

unsigned long ultimoTempo = 0;
bool mostraADC = true;

bool onPowerState1(const String &deviceId, bool &state) {
  digitalWrite(LED_PIN, state);
  return true;
}

void setupWiFi(){
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(200);
}

void setupSinricPro(){
  pinMode(LED_PIN, OUTPUT);
  SinricProSwitch &mySwitch = SinricPro[DEVICE_ID];
  mySwitch.onPowerState(onPowerState1);

  SinricPro.begin(APP_KEY, APP_SECRET);
  SinricPro.restoreDeviceStates(true);
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  setupWiFi();
  setupSinricPro();
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.display();
  Serial.begin(9600);
}

void loop() {

  SinricPro.handle();
  
  int leitura = analogRead(LDR_PIN);
  float tensao = leitura * 3.3 / 4095.0;

  bool escuro = leitura < LIMIAR;   // lógica verdadeira

  // controla LED pelo limiar
  //digitalWrite(LED_PIN, escuro ? HIGH : LOW);

  // troca a tela a cada 1s
  if (millis() - ultimoTempo > 1000) {
    ultimoTempo = millis();
    mostraADC = !mostraADC;
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  if (mostraADC) {
    display.setTextSize(2);
    display.setCursor(0, 0);
    display.println("ADC:");
    display.setCursor(0, 28);
    display.println(leitura);
  } 
  else {
    display.setTextSize(2);
    display.setCursor(0, 0);
    display.println(escuro ? "ESCURO" : "CLARO");

    display.setTextSize(1);
    display.setCursor(0, 36);
    display.print("Tensao: ");
    display.print(tensao, 2);
    display.println("V");
  }
  
  display.display();
  
  delay(200);

}
