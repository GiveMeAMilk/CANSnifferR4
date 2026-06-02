#include <SPI.h>
#include <mcp_can.h>
#include "Arduino_LED_Matrix.h"

ArduinoLEDMatrix matrix;

const int CAN_CS_PIN = 10;

const uint32_t happy[] = {
    0x19819,
    0x80000001,
    0x81f8000
};

const uint32_t heart[] = {
    0x3184a444,
    0x44042081,
    0x100a0040
};

MCP_CAN CAN(CAN_CS_PIN);

void setup()
{
    Serial.begin(115200);
    matrix.begin();

    while (CAN_OK != CAN.begin(MCP_ANY, CAN_500KBPS, MCP_8MHZ))
    {
        Serial.println("CAN init failed...");
        matrix.loadFrame(heart);
        delay(1000);
    }

    CAN.setMode(MCP_NORMAL);

    Serial.println("CAN Sniffer Ready");
    matrix.loadFrame(happy);
}

void loop()
{
    unsigned long id;
    byte len;
    byte buf[8];

    if (CAN_MSGAVAIL == CAN.checkReceive())
    {
        CAN.readMsgBuf(&id, &len, buf);

        Serial.print(millis());
        Serial.print(",");

        Serial.print(id, HEX);
        Serial.print(",");

        Serial.print(len);

        for (int i = 0; i < len; i++)
        {
            Serial.print(",");

            if (buf[i] < 16)
                Serial.print("0");

            Serial.print(buf[i], HEX);
        }

        Serial.println();
    }
}


