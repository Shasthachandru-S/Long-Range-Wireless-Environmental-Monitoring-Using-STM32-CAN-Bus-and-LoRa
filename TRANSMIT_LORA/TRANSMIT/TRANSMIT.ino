
#include <SPI.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <mcp_can.h>
#include <LoRa.h>

//====================================================
// MCP2515 CAN PIN CONFIGURATION - ESP32
//====================================================

#define CAN_SCK       18
#define CAN_MISO      19
#define CAN_MOSI      23
#define CAN_CS         5
#define CAN_INT       27

//====================================================
// LORA PIN CONFIGURATION - ESP32
//====================================================

#define LORA_SCK      14
#define LORA_MISO     12
#define LORA_MOSI     13
#define LORA_SS       26
#define LORA_RST      25
#define LORA_DIO0     33

#define LORA_FREQUENCY 433E6

//====================================================
// LCD CONFIGURATION
//====================================================

#define LCD_SDA       21
#define LCD_SCL       22

LiquidCrystal_I2C lcd(0x27, 16, 2);

//====================================================
// CAN CONFIGURATION
//====================================================

#define CAN_ID        0x123

MCP_CAN CAN0(CAN_CS);

//====================================================
// SEPARATE SPI BUS FOR LORA
//====================================================

SPIClass LoRaSPI(HSPI);

//====================================================
// VARIABLES
//====================================================

unsigned long rxCount = 0;
unsigned long txCount = 0;

uint8_t temperature = 0;
uint8_t humidity = 0;

//====================================================
// SETUP
//====================================================

void setup()
{
    Serial.begin(115200);

    delay(1000);

    Serial.println();
    Serial.println("================================");
    Serial.println(" ESP32 CAN TO LORA TRANSMITTER");
    Serial.println("================================");

    //================================================
    // LCD INITIALIZATION
    //================================================

    Wire.begin(LCD_SDA, LCD_SCL);

    lcd.init();
    lcd.backlight();
    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("ESP32 CAN LORA");

    lcd.setCursor(0, 1);
    lcd.print("INITIALIZING...");

    //================================================
    // CHIP SELECT INITIALIZATION
    //================================================

    pinMode(CAN_CS, OUTPUT);
    pinMode(LORA_SS, OUTPUT);

    digitalWrite(CAN_CS, HIGH);
    digitalWrite(LORA_SS, HIGH);

    //================================================
    // CAN SPI INITIALIZATION
    // Uses default ESP32 VSPI bus
    //================================================

    SPI.begin(
        CAN_SCK,
        CAN_MISO,
        CAN_MOSI,
        CAN_CS
    );

    pinMode(CAN_INT, INPUT);

    Serial.println();
    Serial.println("INITIALIZING MCP2515...");

    if (CAN0.begin(MCP_ANY, CAN_125KBPS, MCP_8MHZ) != CAN_OK)
    {
        Serial.println("MCP2515 INIT FAILED!");

        lcd.clear();
        lcd.print("CAN INIT FAILED");

        while (1)
        {
            delay(1000);
        }
    }

    CAN0.setMode(MCP_NORMAL);

    Serial.println("MCP2515 INITIALIZATION SUCCESS");

    //================================================
    // LORA SPI INITIALIZATION
    // Uses separate HSPI bus
    //================================================

    LoRaSPI.begin(
        LORA_SCK,
        LORA_MISO,
        LORA_MOSI,
        LORA_SS
    );

    LoRa.setSPI(LoRaSPI);

    LoRa.setPins(
        LORA_SS,
        LORA_RST,
        LORA_DIO0
    );

    Serial.println();
    Serial.println("INITIALIZING LORA...");

    if (!LoRa.begin(LORA_FREQUENCY))
    {
        Serial.println("LORA INIT FAILED!");

        lcd.clear();
        lcd.print("LORA INIT FAILED");

        while (1)
        {
            delay(1000);
        }
    }

    //================================================
    // LORA CONFIGURATION
    //================================================

    LoRa.setSpreadingFactor(7);

    LoRa.setSignalBandwidth(125E3);

    LoRa.setCodingRate4(5);

    LoRa.setSyncWord(0x12);

    LoRa.enableCrc();

    LoRa.setTxPower(17, PA_OUTPUT_PA_BOOST_PIN);

    //================================================
    // INITIALIZATION COMPLETE
    //================================================

    Serial.println("LORA INITIALIZATION SUCCESS");

    Serial.println("--------------------------------");
    Serial.println("CAN ID       : 0x123");
    Serial.println("CAN SPEED    : 125 KBPS");
    Serial.println("MCP2515 XTAL : 8 MHz");
    Serial.println("LORA FREQ    : 433 MHz");
    Serial.println("SF           : 7");
    Serial.println("BANDWIDTH    : 125 kHz");
    Serial.println("CODING RATE  : 4/5");
    Serial.println("SYNC WORD    : 0x12");
    Serial.println("CRC          : ENABLED");
    Serial.println("--------------------------------");

    Serial.println("WAITING FOR CAN DATA...");

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("CAN + LORA READY");

    lcd.setCursor(0, 1);
    lcd.print("WAITING CAN DATA");
}

//====================================================
// CAN RECEIVE FUNCTION
//====================================================

void CAN_Receive()
{
    if (CAN0.checkReceive() != CAN_MSGAVAIL)
    {
        return;
    }

    unsigned long rxId = 0;

    unsigned char len = 0;

    unsigned char buf[8] = {0};

    if (CAN0.readMsgBuf(&rxId, &len, buf) != CAN_OK)
    {
        Serial.println("CAN READ ERROR");
        return;
    }

    // Check CAN ID and data length
    if ((rxId & 0x7FF) != CAN_ID || len < 2)
    {
        return;
    }

    temperature = buf[0];

    humidity = buf[1];

    rxCount++;

    Serial.println();
    Serial.println("================================");

    Serial.print("CAN RX COUNT : ");
    Serial.println(rxCount);

    Serial.print("TEMPERATURE  : ");
    Serial.print(temperature);
    Serial.println(" C");

    Serial.print("HUMIDITY     : ");
    Serial.print(humidity);
    Serial.println(" %");

    //================================================
    // ESP32 LCD DISPLAY
    //================================================

    lcd.setCursor(0, 0);

    lcd.print("Temp: ");

    lcd.print(temperature);

    lcd.print(" C     ");

    lcd.setCursor(0, 1);

    lcd.print("Humidity: ");

    lcd.print(humidity);

    lcd.print("%    ");

    //================================================
    // TRANSMIT DATA THROUGH LORA
    //================================================

    LoRa_Transmit(temperature, humidity);
}

//====================================================
// LORA TRANSMIT FUNCTION
//====================================================

void LoRa_Transmit(uint8_t temp, uint8_t hum)
{
    char txData[32];

    // Create readable data packet
    snprintf(
        txData,
        sizeof(txData),
        "T:%u,H:%u",
        (unsigned int)temp,
        (unsigned int)hum
    );

    // Start LoRa packet
    LoRa.beginPacket();

    // Send temperature and humidity
    LoRa.print(txData);

    // End packet and transmit
    int result = LoRa.endPacket();

    if (result == 1)
    {
        txCount++;

        Serial.println("--------------------------------");

        Serial.print("LORA TRANSMITTED : ");

        Serial.println(txData);

        Serial.print("LORA TX COUNT    : ");

        Serial.println(txCount);
    }
    else
    {
        Serial.println("LORA TRANSMISSION FAILED");
    }

    Serial.println("================================");
}

//====================================================
// MAIN LOOP
//====================================================

void loop()
{
    CAN_Receive();
}
