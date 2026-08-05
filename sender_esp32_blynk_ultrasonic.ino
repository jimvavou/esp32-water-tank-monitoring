#include <WiFi.h>
#include <esp_now.h>
#include <BlynkSimpleEsp32.h>

// 👉 MAC του Receiver
uint8_t peerAddress[] = {0xCC, 0xBA, 0x97, 0x1D, 0x41, 0xF0};

// WiFi Router credentials
const char* ssid = "Galaxy1";
const char* password = "0987654321";

#define BLYNK_TEMPLATE_ID "TMPL4RwzdUmJv"
#define BLYNK_TEMPLATE_NAME "lolin"
#define BLYNK_AUTH_TOKEN "_sMOJlM9rWMI3tougULReS980SuumtJo"

// Ultrasonic pins - άλλαξα σε pins που συνήθως δουλεύουν καλά στο Lolin S3 Mini
const int trigPin = 4;
const int echoPin = 5;

// Timing
unsigned long lastSwitch = 0;
bool usingEspNow = true;

float lastDistance = 0;

// ✅ Callback αποστολής ESP-NOW
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("Send Status: ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Success" : "Fail");
}

// ✅ Μέτρηση απόστασης
float measureDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);
  float distanceCm = duration * 0.0343 / 2;
  return distanceCm;
}

// ✅ Ρύθμιση ESP-NOW
bool setupEspNow() {
  WiFi.disconnect(true);
  delay(100);
  WiFi.mode(WIFI_STA);
  delay(100);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed");
    return false;
  }

  esp_now_register_send_cb(OnDataSent);

  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, peerAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (!esp_now_is_peer_exist(peerAddress)) {
    if (esp_now_add_peer(&peerInfo) != ESP_OK) {
      Serial.println("Failed to add peer");
      return false;
    }
  }

  Serial.println("ESP-NOW Ready");
  return true;
}

// ✅ Ρύθμιση WiFi + Blynk (με Blynk.begin)
bool setupWiFi() {
  Serial.println("Connecting to WiFi + Blynk...");
  WiFi.disconnect(true);
  delay(100);
  // Ξεκινάει WiFi και Blynk μαζί
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, password);

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 10000) {
    Serial.print(".");
    delay(500);
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nConnected to WiFi!");
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());
    return true;
  } else {
    Serial.println("\nFailed to connect to WiFi");
    return false;
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  if (!setupEspNow()) {
    Serial.println("ESP-NOW setup failed");
  }
  lastSwitch = millis();
}

void loop() {
  unsigned long now = millis();

  if (usingEspNow && now - lastSwitch > 10000) {
    Serial.println("\n🔁 Switching to WiFi/Blynk...");
    esp_now_deinit();
    delay(100);
    if (setupWiFi()) {
      usingEspNow = false;
    } else {
      Serial.println("WiFi setup failed, retrying ESP-NOW");
      setupEspNow();
      usingEspNow = true;
    }
    lastSwitch = now;
  } 
  else if (!usingEspNow && now - lastSwitch > 30000) {
    Serial.println("\n🔁 Switching to ESP-NOW...");
    WiFi.disconnect(true);
    delay(100);
    if (setupEspNow()) {
      usingEspNow = true;
    } else {
      Serial.println("ESP-NOW setup failed, retrying WiFi");
      setupWiFi();
      usingEspNow = false;
    }
    lastSwitch = now;
  }

  float distance = measureDistance();

  if (usingEspNow) {
    char msg[50];
    snprintf(msg, sizeof(msg), "Distance: %.2f cm", distance);
    Serial.println(msg);
    esp_now_send(peerAddress, (uint8_t *)msg, strlen(msg));
  } else {
    Serial.print("📶 Sending to Blynk: ");
    Serial.println(distance);
    Blynk.virtualWrite(V2, distance);
    Blynk.run();
  }

  delay(1000);
}
