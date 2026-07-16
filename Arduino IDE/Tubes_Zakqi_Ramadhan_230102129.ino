#include <ESP8266WiFi.h>
#include <ThingSpeak.h>
#include <NewPing.h>

#define SECRET_SSID "Kontrakan Teknik"
#define SECRET_PASS "sabang-merauke23"

#define SECRET_CH_ID 3428186
#define SECRET_WRITE_APIKEY "1U4FO0I6P5GDDVLH"

#define TRIGGER_PIN D5
#define ECHO_PIN D6
#define BUZZER_PIN D2
#define MAX_DISTANCE 200

NewPing sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE);
WiFiClient client;

void setup() {
  Serial.begin(115200);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.print("Menghubungkan ke WiFi");

  WiFi.begin(SECRET_SSID, SECRET_PASS);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  ThingSpeak.begin(client);
}

void loop() {

  int jarak = sonar.ping_cm();

  int statusAntrean = 0;
  static int totalAntrean = 0;

  Serial.print("Jarak: ");
  Serial.print(jarak);
  Serial.println(" cm");

  if (jarak > 0 && jarak < 30) {
    digitalWrite(BUZZER_PIN, HIGH);
    statusAntrean = 1;
    totalAntrean++;
  } else {
    digitalWrite(BUZZER_PIN, LOW);
    statusAntrean = 0;
  }

  ThingSpeak.setField(1, statusAntrean);
  ThingSpeak.setField(2, totalAntrean);

  int response = ThingSpeak.writeFields(SECRET_CH_ID, SECRET_WRITE_APIKEY);

  if (response == 200) {
    Serial.println("Data berhasil dikirim ke ThingSpeak");
  } else {
    Serial.print("Gagal mengirim. Error: ");
    Serial.println(response);
  }

  delay(15000);
}