/*******************************************************
 Caix a d'água IoT - ESP8266 (NodeMCU) + Blynk
 - Sensor de boia (float switch) no pino D2
 - Usa INPUT_PULLUP (boia fecha para GND => leitura LOW quando acionada)
 - Envia notificação via Blynk quando a caixa fica cheia
*******************************************************/

#define BLYNK_TEMPLATE_ID "SEU_TEMPLATE_ID"
#define BLYNK_DEVICE_NAME "Caixa de Água"
#define BLYNK_AUTH_TOKEN  "SEU_TOKEN"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

char ssid[] = "SUA_REDE_WIFI";
char pass[] = "SUA_SENHA_WIFI";

#define SENSOR_PIN D2         // pino onde a boia está ligada (D2 => GPIO4)
#define VIRT_PIN_STATUS V1    // virtual pin para status no app (opcional)
const unsigned long DEBOUNCE_MS = 50;

bool aguaCheia = false;
int lastReading = HIGH;
unsigned long lastDebounceTime = 0;

void setup() {
  Serial.begin(115200);
  delay(10);
  pinMode(SENSOR_PIN, INPUT_PULLUP); // boia normalmente aberta; fecha para GND quando acionada
  // (se seu sensor for ativo HIGH, mude para INPUT e ajuste lógica)
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Envia estado inicial ao Blynk
  bool estadoInicial = (digitalRead(SENSOR_PIN) == LOW);
  aguaCheia = estadoInicial;
  Blynk.virtualWrite(VIRT_PIN_STATUS, aguaCheia ? 1 : 0);
  Serial.print("Estado inicial - Caixa cheia? ");
  Serial.println(aguaCheia ? "SIM" : "NAO");
}

void loop() {
  Blynk.run();
  verificarSensor();
}

void verificarSensor() {
  int leitura = digitalRead(SENSOR_PIN); // HIGH quando aberta (pullup), LOW quando fechada (cheia)
  if (leitura != lastReading) {
    lastDebounceTime = millis();
    lastReading = leitura;
  }

  if ((millis() - lastDebounceTime) > DEBOUNCE_MS) {
    bool estadoAtual = (leitura == LOW); // true = boia acionada = caixa cheia
    if (estadoAtual != aguaCheia) {
      aguaCheia = estadoAtual;
      if (aguaCheia) {
        Serial.println(">>> CAIXA CHEIA detectada!");
        // Notificação push (Blynk)
        Blynk.notify("🚰 Sua caixa de água está CHEIA!");
      } else {
        Serial.println(">>> Nivel REDUZIDO (não mais cheia).");
      }
      // Atualiza widget/variável no app
      Blynk.virtualWrite(VIRT_PIN_STATUS, aguaCheia ? 1 : 0);
    }
  }
}
