
#include <WiFi.h>
#include <ThingSpeak.h>
#include <DHT.h>

// Pin sensor DHT11
#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// WiFi
const char* ssid = "Umi Connect";
const char* password = "umiukhuwah";

// ThingSpeak
unsigned long channelID = 1234567;
const char* writeAPIKey = "MASUKKAN_WRITE_API_KEY";

WiFiClient client;

void setup() {
  Serial.begin(115200);

  dht.begin();

  // Menghubungkan ESP32 ke WiFi
  WiFi.begin(ssid, password);

  Serial.print("Menghubungkan ke WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi berhasil terhubung!");

  ThingSpeak.begin(client);
}

void loop() {
  // Membaca suhu dan kelembapan
  float suhu = dht.readTemperature();
  float kelembapan = dht.readHumidity();

  // Memeriksa pembacaan sensor
  if (isnan(suhu) || isnan(kelembapan)) {
    Serial.println("Sensor DHT11 gagal dibaca!");
    delay(2000);
    return;
  }

  // Menampilkan hasil sensor
  Serial.print("Suhu: ");
  Serial.print(suhu);
  Serial.println(" °C");

  Serial.print("Kelembapan: ");
  Serial.print(kelembapan);
  Serial.println(" %");

  // Mengirim data ke ThingSpeak
  ThingSpeak.setField(1, suhu);
  ThingSpeak.setField(2, kelembapan);

  int status = ThingSpeak.writeFields(
    channelID, writeAPIKey
  );

  if (status == 200) {
    Serial.println("Data berhasil dikirim ke ThingSpeak!");
  } else {
    Serial.print("Gagal mengirim data. Kode: ");
    Serial.println(status);
  }

  // Tunggu 20 detik sebelum mengirim data berikutnya
  delay(20000);
}
