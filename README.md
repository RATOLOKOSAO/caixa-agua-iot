# 💧 Monitoramento IoT da Caixa de Água

Projeto IoT para detectar quando a caixa de água de uma residência está cheia e enviar notificação para o celular via **Blynk**.

## 📌 Objetivo
Monitorar o nível da caixa de água e alertar o usuário quando atingir a capacidade máxima.

---

## 🛠 Componentes

| Quantidade | Componente | Observação |
|------------|------------|------------|
| 1 | ESP8266 (NodeMCU ou Wemos D1 Mini) | Microcontrolador com Wi-Fi |
| 1 | Sensor de nível (boia mecânica ou capacitivo) | Detecta água no nível máximo |
| 1 | Resistor 10kΩ | Pull-down no pino do sensor |
| 3 | Cabos jumper | Conexões |
| 1 | Fonte 5V | Alimentação do ESP8266 |

---

## 📐 Esquema de Ligação

![Esquema de Ligação](circuito/esquema_ligacao.png)


