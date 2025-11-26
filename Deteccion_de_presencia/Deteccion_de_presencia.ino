#include <ld2410.h>   // Ya no se usa, pero lo dejo porque tú lo tenías
#include <WiFi.h>
#include <HTTPClient.h>

// ================= WIFI =================
const char* ssid = "Syringa";
const char* password = "Karencia123";

// ================= THINGSPEAK =================
String tsWriteAPIKey = "75FKMIC1VLNW3Z7X";
String tsURL = "https://api.thingspeak.com/update?api_key=";

// ================= RADAR (modo OUT) =================
// Usaremos solo el pin OUT del LD2410C
#define RADAR_OUT 33   // OUT → ESP32

// ================= MOTOR L298N =================
#define IN1 26
#define IN2 27
#define ENA 25

bool presencia = false;
bool motorEstado = false;

// =======================================================
void setup() {
  Serial.begin(115200);
  delay(500);

  // ----- MOTOR -----
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);

  // ----- RADAR OUT -----
  pinMode(RADAR_OUT, INPUT); 

  // ----- WIFI -----
  WiFi.begin(ssid, password);
  Serial.print("Conectando a WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(400);
  }

  Serial.println("\nWiFi conectado.");
}

// =======================================================
void loop() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 200);
  // =================== DETECCIÓN POR OUT ===================
  int estadoRadar = digitalRead(RADAR_OUT);

  if (estadoRadar == HIGH) {
    presencia = true;
    Serial.println("Persona detectada (pin OUT)");
    encenderMotor();
  } else {
    presencia = false;
    Serial.println("Sin presencia (pin OUT)");
    apagarMotor();
  }

  // ======== ENVIAR DATOS ========
  enviarThingSpeak(motorEstado, presencia);

  delay(2000);  // ThingSpeak
}

// =======================================================
// ================= MOTOR ===============================
void encenderMotor() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 200);
  motorEstado = true;
}

void apagarMotor() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 200);
  motorEstado = false;
}

// =======================================================
// =============== THINGSPEAK ============================
void enviarThingSpeak(bool motor, bool presence) {
  if (WiFi.status() != WL_CONNECTED) return;

  HTTPClient http;
  String url = tsURL + tsWriteAPIKey +
               "&field1=" + String(motor ? 1 : 0) +
               "&field2=" + String(presence ? 1 : 0);

  http.begin(url);
  int httpCode = http.GET();

  if (httpCode > 0) {
    Serial.println("ThingSpeak actualizado");
  } else {
    Serial.println("Error enviando a ThingSpeak");
  }

  http.end();
}
