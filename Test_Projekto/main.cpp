/**
 * @file   main.cpp
 * @author Ken Henry Andersen
 * @brief  HTTP POST example modified to report temperature and humidity to ThingsBoard.
 */

#include "mbed.h"
#include "HTS221Sensor.h"
#include "WiFiInterface.h"
#include "TCPSocket.h"

#define WAIT_TIME_MS 5000ms

// WiFi credentials and ThingsBoard server details
const char *ssid = "Sondre_2Ghz";
const char *password = "VQWdvmsP1899";
const char *ACCESS_TOKEN = "Wqzy1l1F8kGrj1jfMM8s";
const char *HTTP_SERVER_ADDR = "192.168.1.143"; // e.g., "demo.thingsboard.io" if using ThingsBoard's demo server
const int HTTP_SERVER_PORT = 9090; // Typically 80 for HTTP

DevI2C i2c(PB_11, PB_10);
HTS221Sensor hts221(&i2c);

int main() {
    printf("Initializing the HTS221 sensor...\n");

    if (hts221.init(NULL) != 0) {
        printf("Failed to initialize the HTS221 sensor!\n");
        return -1;
    }

    if (hts221.enable() != 0) {
        printf("Failed to enable the HTS221 sensor!\n");
        return -1;
    }

    printf("Connecting to %s...\n", ssid);
    WiFiInterface *wifi = WiFiInterface::get_default_instance();
    if (!wifi) {
        printf("ERROR: No WiFiInterface found.\n");
        return -1;
    }

    if (wifi->connect(ssid, password, NSAPI_SECURITY_WPA_WPA2) != 0) {
        printf("Failed to connect to WiFi network.\n");
        return -1;
    }

    printf("Connected to the WiFi network.\n");

    TCPSocket socket;
    socket.open(wifi);

    SocketAddress address;
    wifi->gethostbyname(HTTP_SERVER_ADDR, &address);
    address.set_port(HTTP_SERVER_PORT);
    socket.connect(address);

    DigitalOut led(LED1);

    while (true) {
        led = !led;

        float temp;
        float hum;
        hts221.get_temperature(&temp);
        hts221.get_humidity(&hum);
        printf("Temperature: %.2f C, Humidity: %.2f %%\n", temp, hum);

        char http_body[128];
        sprintf(http_body, "{\"temperature\": %.2f, \"humidity\": %.2f}", temp, hum);

        char http_request[512];
        sprintf(http_request, "POST /api/v1/%s/telemetry HTTP/1.1\r\n"
                              "Host: %s\r\n"
                              "Connection: close\r\n"
                              "Content-Type: application/json\r\n"
                              "Content-Length: %d\r\n\r\n"
                              "%s", ACCESS_TOKEN, HTTP_SERVER_ADDR, strlen(http_body), http_body);

        nsapi_size_t bytes_to_send = strlen(http_request);
        nsapi_size_or_error_t sent_bytes = socket.send(http_request, bytes_to_send);
        if (sent_bytes < 0) {
            printf("Failed to send data: %d\n", sent_bytes);
        } else {
            printf("Sent %d bytes to ThingsBoard.\n", sent_bytes);
        }

        ThisThread::sleep_for(WAIT_TIME_MS);
    }

    socket.close();
    wifi->disconnect();
}