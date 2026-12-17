
#include <Arduino.h>
#include <Wire.h>
#include <BH1750.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>


// I2C CONFIGURATION

#define SDA_PIN 8
#define SCL_PIN 10

#define BH1750_ADDR 0x23
#define OLED_ADDR 0x3C


// OLED CONFIGURATION

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(
    SCREEN_WIDTH,
    SCREEN_HEIGHT,
    &Wire,
    OLED_RESET
);


// BH1750 SENSOR

BH1750 lightMeter(BH1750_ADDR);

bool sensorReady = false;
bool oledReady = false;


// I2C SCANNER

void scanI2C() {

    Serial.println("\nScanning I2C bus...");

    for (uint8_t address = 1; address < 127; address++) {

        Wire.beginTransmission(address);

        if (Wire.endTransmission() == 0) {

            Serial.print("Device found at 0x");

            if (address < 16)
                Serial.print("0");

            Serial.println(address, HEX);
        }
    }
}


// OLED DISPLAY

void showLightLevel(float lux) {

    if (!oledReady) return;

    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);

    // Heading
    display.setTextSize(1);
    display.setCursor(43, 0);
    display.println("BH1750");

    display.drawLine(
        0, 12, 127, 12,
        SSD1306_WHITE
    );

    // Large lux reading
    display.setTextSize(2);
    display.setCursor(0, 22);

    display.print(lux,2);

    // Unit
    display.setTextSize(1);
    display.setCursor(65, 28);
    display.println("lx");

    // Description
    display.setCursor(0, 52);
    display.println("Light Intensity");

    display.display();
}


// SETUP

void setup() {

    Serial.begin(115200);
    delay(1500);

    Serial.println();
    Serial.println("======================");
    Serial.println(" BH1750 + OLED TEST");
    Serial.println("======================");

    // Initialize I2C
    Wire.begin(SDA_PIN, SCL_PIN);
    Wire.setClock(100000);

    Serial.println("SDA: GPIO8");
    Serial.println("SCL: GPIO10");

    scanI2C();

    // Initialize OLED
    if (display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDR,
        true,
        false
    )) {

        oledReady = true;
        Serial.println("[OLED] Ready");

        display.clearDisplay();
        display.setTextColor(SSD1306_WHITE);
        display.setTextSize(1);

        display.setCursor(15, 20);
        display.println("BH1750 Sensor");

        display.setCursor(25, 40);
        display.println("Starting...");

        display.display();

    } else {
        Serial.println("[OLED] Failed");
    }

    // Initialize BH1750
    if (lightMeter.begin(
        BH1750::CONTINUOUS_HIGH_RES_MODE
    )) {

        sensorReady = true;
        Serial.println("[BH1750] Ready");

    } else {
        Serial.println("[BH1750] Failed");
    }

    delay(1000);
}


// MAIN LOOP

void loop() {

    if (!sensorReady) {

        Serial.println("BH1750 not initialized");

        if (oledReady) {
            display.clearDisplay();
            display.setTextSize(1);
            display.setTextColor(SSD1306_WHITE);
            display.setCursor(0, 25);
            display.println("BH1750 not found");
            display.display();
        }

        delay(2000);
        return;
    }

    float lux = lightMeter.readLightLevel();

    if (lux < 0) {

        Serial.println("BH1750 reading failed");

    } else {

        Serial.print("Light intensity: ");
        Serial.print(lux, 2);
        Serial.println(" lux");

        showLightLevel(lux);
    }

    delay(1000);
}
