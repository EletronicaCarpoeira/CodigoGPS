#include <TinyGPS++.h>

// No ESP32, usamos pinos de hardware dedicados para a Serial2
#define RXD2 16 // Conectado no TXD do GPS
#define TXD2 17 // Conectado no RXD do GPS
const uint32_t GPSBaud = 9600;

// Inicializa a biblioteca TinyGPS++
TinyGPSPlus gps;

void setup() {
  // Comunicação com o Monitor Serial do PC (Padrão de 115200 para ESP32)
  Serial.begin(115200);
  
  // Inicializa a Serial2 nativa do ESP32 nos pinos 16 e 17
  Serial2.begin(GPSBaud, SERIAL_8N1, RXD2, TXD2);

  Serial.println("Aquisitando informações do GPS no ESP32! :)");
}

void loop() {
  bool recebido = false;

  // Lê os dados diretamente da Serial2 do ESP32
  while (Serial2.available() > 0) {
    if (gps.encode(Serial2.read())) {
      recebido = true;
    }
  }

  // Se o GPS processou novas informações válidas
  if (recebido) {
    Serial.println("\n=== DADOS ATUALIZADOS ===");

    // 1. Satélites Conectados
    Serial.print("Satélites conectados: ");
    if (gps.satellites.isValid()) {
      Serial.println(gps.satellites.value());
    } else {
      Serial.println("Buscando...");
    }

    // 2. Latitude e Longitude
    if (gps.location.isValid()) {
      Serial.print("Latitude: ");
      Serial.println(gps.location.lat(), 6);
      Serial.print("Longitude: ");
      Serial.println(gps.location.lng(), 6);
    } else {
      Serial.println("Localização: Aguardando sinal dos satélites...");
    }

    // 3. Altitude e Velocidade
    if (gps.altitude.isValid()) {
      Serial.print("Altitude: ");
      Serial.print(gps.altitude.meters());
      Serial.println(" metros");
    }

    if (gps.speed.isValid()) {
      Serial.print("Velocidade: ");
      Serial.print(gps.speed.kmph());
      Serial.println(" km/h");
    }

    // 4. Data e Hora (com fuso horário integrado)
    if (gps.date.isValid() && gps.time.isValid()) {
      int ano = gps.date.year();
      byte mes = gps.date.month();
      byte dia = gps.date.day();
      
      int hora = gps.time.hour();
      byte minuto = gps.time.minute();
      byte segundo = gps.time.second();

      // Ajuste do fuso horário (-3 para o horário de Brasília)
      int fusoHorario = -3;
      int horaCorrigida = hora + fusoHorario;
      
      if (horaCorrigida < 0) {
        horaCorrigida += 24; // Evita que a hora fique negativa de madrugada
      }

      Serial.print("Data: ");
      Serial.print(String(dia) + "/" + String(mes) + "/" + String(ano));
      Serial.print("      ");        
      Serial.print("Hora: ");
      
      // Organiza a formatação para sempre mostrar dois dígitos
      if (horaCorrigida < 10) Serial.print("0");
      Serial.print(horaCorrigida);
      Serial.print(":");
      if (minuto < 10) Serial.print("0");
      Serial.print(minuto);
      Serial.print(":");
      if (segundo < 10) Serial.print("0");
      Serial.println(segundo);
    }

    Serial.println("--------------------------------");
    delay(1000); // Aguarda 1 segundo para não sobrecarregar o processador
  }
}