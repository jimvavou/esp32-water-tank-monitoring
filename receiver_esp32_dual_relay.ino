#include <WiFi.h>
#include <esp_now.h>

int IN1 = 4;  // GPIO4
int IN2 = 5;  // GPIO5

#define ON  0
#define OFF 1

float lastDistance = -1;  // Τελευταία απόσταση που έλαβε

void OnDataRecv(const uint8_t *mac, const uint8_t *data, int len) {
  String msg;
  for (int i = 0; i < len; i++) {
    msg += (char)data[i];
  }

  Serial.print("📨 Received: ");
  Serial.println(msg);

  int idx = msg.indexOf(":");
  if (idx > 0) {
    lastDistance = msg.substring(idx + 1).toFloat();
    Serial.print("📏 Distance stored: ");
    Serial.println(lastDistance);
  } else {
    Serial.println("⚠️ Couldn't parse distance");
  }
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  Serial.println(WiFi.macAddress());

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  digitalWrite(IN1, OFF);
  digitalWrite(IN2, OFF);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed");
    return;
  }

  esp_now_register_recv_cb(OnDataRecv);
}

void loop() {
  // Το ρελέ ανοιγοκλείνει συνεχώς βάσει της τελευταίας τιμής distance
  if (lastDistance > 50.0) {
    digitalWrite(IN1, ON);
    digitalWrite(IN2, OFF);
    Serial.println("✅ Relay 1 ON");
  } else if (lastDistance < 10.0) {
    digitalWrite(IN1, OFF);
    digitalWrite(IN2, ON);
    Serial.println("✅ Relay 2 ON");
  } else {
    digitalWrite(IN1, OFF);
    digitalWrite(IN2, OFF);
    Serial.println("❌ Both relays OFF");
  }

  delay(500); // Ρυθμίζει κάθε πόσο ελέγχει την απόσταση
}
