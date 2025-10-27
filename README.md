# ESP8266 Environmental Monitor

Un proyecto de monitorización ambiental con ESP8266 que mide temperatura, humedad del aire y humedad del suelo, mostrando los datos en una página web minimalista y compatible con tablets antiguas.

## Hardware

- **Microcontrolador:** ESP8266 (NodeMCU o Wemos D1 mini)
- **Sensores:**
  - DHT22 → temperatura y humedad relativa del aire
  - Capacitive Soil Moisture Sensor v2 → humedad del suelo (convertida a porcentaje)

## Funcionalidades

- Lectura de los sensores en tiempo real
- Servidor web integrado en el ESP8266 (`/data` endpoint JSON)
- Visualización de los datos en gráficos:
  - Temperatura (°C)
  - Humedad del aire (%)
  - Humedad del suelo (%)
- Valores actuales mostrados en números grandes encima del gráfico
- Compatible con tablets y navegadores antiguos (sin frameworks pesados)


## Software

- **Lenguaje:** C++ con framework Arduino para ESP8266
- **Dependencias:**
  - `DHT.h`
  - `ESP8266WiFi.h`
  - `ESP8266WebServer.h`

