#include <OneWire.h>
#include <DallasTemperature.h>
#include <Wire.h>
#include <Adafruit_SHT31.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ================= OLED =================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ================= DS18B20 =================
#define ONE_WIRE_BUS 5
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// ================= SHT31 =================
Adafruit_SHT31 sht31 = Adafruit_SHT31();

// ================= RELAY =================
#define RELAY_HEATER 26
#define RELAY_FAN    25

// ================= SETPOINT =================
#define SUHU_ON   32.1
#define SUHU_OFF  35.0

#define FAN_ON_TEMP   30.0
#define FAN_OFF_TEMP  28.0

bool heaterStatus = false;
bool fanStatus    = false;

void setup() {
Serial.begin(115200);
Wire.begin(21, 22);

pinMode(RELAY_HEATER, OUTPUT);
pinMode(RELAY_FAN, OUTPUT);

// Relay ACTIVE LOW (OFF)
digitalWrite(RELAY_HEATER, HIGH);
digitalWrite(RELAY_FAN, HIGH);

if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
Serial.println("OLED tidak ditemukan!");
while (1);
}

display.clearDisplay();
display.setTextSize(1);
display.setTextColor(WHITE);

sensors.begin();

if (!sht31.begin(0x44)) {
Serial.println("SHT31 tidak ditemukan!");
while (1);
}

Serial.println("SYSTEM READY");
}

void loop() {
sensors.requestTemperatures();

float suhuDS  = sensors.getTempCByIndex(0);
float suhuSHT = sht31.readTemperature();
float humSHT  = sht31.readHumidity();

bool sensorValid = !isnan(suhuSHT) && !isnan(humSHT);

// ===== FAIL SAFE =====
if (!sensorValid) {
heaterStatus = false;
fanStatus    = false;
} else {


// ===== HEATER CONTROL =====
if (suhuSHT < SUHU_ON) {
  heaterStatus = true;
} 
else if (suhuSHT >= SUHU_OFF) {
  heaterStatus = false;
}

// ===== FAN CONTROL =====
if (suhuSHT >= FAN_ON_TEMP) {
  fanStatus = true;
} 
else if (suhuSHT <= FAN_OFF_TEMP) {
  fanStatus = false;
}

// ===== ANTI KONFLIK =====
if (heaterStatus && fanStatus) {
  fanStatus = false;
}

}

// ===== OUTPUT =====
digitalWrite(RELAY_HEATER, heaterStatus ? LOW : HIGH);
digitalWrite(RELAY_FAN, fanStatus ? LOW : HIGH);

// ===== SERIAL =====
Serial.println("===== DATA =====");

if (suhuDS == DEVICE_DISCONNECTED_C) {
Serial.println("DS18B20 : ERROR");
} else {
Serial.print("DS18B20 : ");
Serial.print(suhuDS);
Serial.println(" C");
}

Serial.print("SHT31 T : ");
Serial.print(suhuSHT);
Serial.println(" C");

Serial.print("SHT31 H : ");
Serial.print(humSHT);
Serial.println(" %");

Serial.print("Heater  : ");
Serial.println(heaterStatus ? "ON" : "OFF");

Serial.print("Fan     : ");
Serial.println(fanStatus ? "ON" : "OFF");

Serial.println("================\n");

// ===== OLED =====
display.clearDisplay();

display.setCursor(0, 0);
display.println("DATA SENSOR");

display.setCursor(0, 12);
display.print("DS: ");
if (suhuDS == DEVICE_DISCONNECTED_C) {
display.print("ERR");
} else {
display.print(suhuDS);
display.print("C");
}

display.setCursor(0, 24);
display.print("T: ");
display.print(suhuSHT);
display.print("C");

display.setCursor(0, 36);
display.print("H: ");
display.print(humSHT);
display.print("%");

display.setCursor(0, 50);
display.print("Heat:");
display.print(heaterStatus ? "ON " : "OFF");

display.setCursor(64, 50);
display.print("Fan:");
display.print(fanStatus ? "ON" : "OFF");

display.display();

delay(2000);
}
