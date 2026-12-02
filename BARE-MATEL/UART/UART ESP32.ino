// ESP32 UART Receiver

#define RXD2 16
#define TXD2 17

String receivedData = "";

void setup()
{
    Serial.begin(9600);

    // UART2: 9600 baud
    Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);

    Serial.println("ESP32 UART Receiver Started");
}

void loop()
{
    while (Serial2.available() > 0)
    {
        char incomingData = Serial2.read();

        if (incomingData == '\n')
        {
            receivedData.trim();

            if (receivedData.length() > 0)
            {
                Serial.print("STM32 Message: ");
                Serial.println(receivedData);

                if (receivedData == "OBJECT DETECTED")
                {
                    Serial.println("Object Detected!");
                }
                else if (receivedData == "NO OBJECT DETECTED")
                {
                    Serial.println("No Object Detected!");
                }
            }

            receivedData = "";
        }
        else if (incomingData != '\r')
        {
            if (receivedData.length() < 100)
            {
                receivedData += incomingData;
            }
        }
    }
}