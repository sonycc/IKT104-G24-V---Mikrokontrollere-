/**
 * @file   main.cpp
 * @author Ken Henry Andersen
 * @brief  HTTP POST example.
 */

#include "mbed.h"
#include "HTS221/HTS221Sensor.h"

#define WAIT_TIME_MS 2000ms


DevI2C i2c(PB_11, PB_10);
HTS221Sensor hts221(&i2c);

    float hum;
    float temp;




// Access token for making POST requests to HTTP server
const char *ACCESS_TOKEN = "Wqzy1l1F8kGrj1jfMM8s";

// IP address to HTTP server
const char *HTTP_SERVER_ADDR = "192.168.1.143";

constexpr uint16_t HTTP_SERVER_PORT = 9090;
constexpr uint32_t HTTP_REQUEST_BUFFER_SIZE = 300;
constexpr uint32_t JSON_CONTENT_BUFFER_SIZE = 100;
constexpr uint32_t HTTP_RESPONSE_BUFFER_SIZE = 400;

int main() {
  DigitalOut rled(LED1); // GPIO PA_5


    // Init HTS221 with default params (NULL)
  if (hts221.init(NULL) != 0) {
    printf("Failed to initialize HTS221 device!\n");
  }

  // Power up the HTS221 device
  if (hts221.enable() != 0) {
    printf("Failed to power up HTS221 device!\n");
  }




  // Get pointer to default network interface
  NetworkInterface *network = nullptr;

  do {
    printf("Get pointer to default network interface...\n");
    network = NetworkInterface::get_default_instance();

    if (!network) {
      printf("Failed to get default network interface\n");
    }

    ThisThread::sleep_for(1000ms);
  } while (network == nullptr);

  nsapi_size_or_error_t result;

  do {
    printf("Connecting to the network...\n");
    result = network->connect();

    if (result != 0) {
      printf("Failed to connect to network: %d\n", result);
    }
  } while (result != 0);

  SocketAddress address;

  do {
    printf("Get local IP address...\n");
    result = network->get_ip_address(&address);

    if (result != NSAPI_ERROR_OK) {
      printf("Failed to get local IP address: %d\n", result);
    }
  } while (result != NSAPI_ERROR_OK);

  printf("Connected to WLAN and got IP address %s\n", address.get_ip_address());

  float value1 = 0.0;
  int32_t value2 = 0;

  while (true) {
    rled = !rled; // Toggle "running" LED
    ThisThread::sleep_for(WAIT_TIME_MS);

    /**
     * From Git Bash start Docker container med ThingsBoard:
     * docker run -d -p 9090:9090 -p 1883:1883 -p 5683:5683/udp -v tb-data:/data
     * -v tb-logs:/var/log/thingsboard --name thingsboard
     * --restart unless-stopped thingsboard/tb:3.1.1
     *
     * Note: If Docker reports that ports are not available, check with command:
     * netsh int ipv4 show excludedportrange protocol=tcp
     * that port is not within any Port Exclusion Ranges. If so, just change to
     * another port.
     *
     * Post temperature data to localhost TCP port 9090. Note the device access
     * key must be set:
     * curl -v -X POST -d '{"temperature": 31.99}'
     * http://localhost:9090/api/v1/<device key>/telemetry --header
     * "Content-Type: application/json"
     */

    // Send HTTP POST request
    static char http_request[HTTP_REQUEST_BUFFER_SIZE];
    static char json_content[JSON_CONTENT_BUFFER_SIZE];

        hts221.get_humidity(&hum);
        hts221.get_temperature(&temp);
        printf("Humidity: %.1f %% | Temperature: %.1f C\n", hum, temp);

    snprintf(json_content, JSON_CONTENT_BUFFER_SIZE,
             "{\"Humidity\": %.2f, \"Temperature\": %.2f}", hum, temp);

    snprintf(http_request, HTTP_REQUEST_BUFFER_SIZE,
             "POST /api/v1/%s/telemetry HTTP/1.1\r\n"
             "Host: %s\r\n"
             "Connection: close\r\n"
             "Content-Type: application/json\r\n"
             "Content-Length: %u\r\n"
             "\r\n",
             ACCESS_TOKEN, HTTP_SERVER_ADDR, strlen(json_content));

    strcat(http_request, json_content);

    TCPSocket socket;

    result = socket.open(network);

    if (result != NSAPI_ERROR_OK) {
      printf("Failed to open TCPSocket: %d\n", result);
      continue;
    }

    result = network->gethostbyname(HTTP_SERVER_ADDR, &address);

    if (result != 0) {
      printf("Failed to set IP address of HTTP server: %d\n", result);
      continue;
    }

    // Set server TCP port number
    address.set_port(HTTP_SERVER_PORT);

    // Connect to server at the given address
    result = socket.connect(address);

    // Check result
    if (result != 0) {
      printf("Failed to connect to HTTP server: %d\n", result);
      continue;
    }

    printf("\nSuccessfully connected to HTTP server @%s:%u\n", HTTP_SERVER_ADDR,
           HTTP_SERVER_PORT);

    // The request might not be fully sent in one go,
    // so keep track of how much we have sent
    nsapi_size_t bytes_to_send = strlen(http_request);
    nsapi_size_or_error_t sent_bytes = 0;

    printf("\nSending message: \n%s\n\n", http_request);

    // Loop as long as there are more data to send
    while (bytes_to_send) {
      // Try to send the remaining data.
      // send() returns how many bytes were actually sent
      sent_bytes = socket.send(http_request + sent_bytes, bytes_to_send);

      if (sent_bytes < 0) {
        // Negative return values from send() are errors
        break;
      } else {
        printf("Sent %d bytes\n", sent_bytes);
      }

      bytes_to_send -= sent_bytes;
    }

    if (sent_bytes < 0) {
      printf("Sending HTTP POST failed with error code: %d\n", sent_bytes);
      continue;
    }

    printf("Complete message sent\n");

    // The respone needs to be stored in memory. The memory object is called a
    // buffer. If you make this buffer static it will be placed in bss (memory
    // for global and static variables) and won't use the main thread stack
    // memory
    static char http_response[HTTP_RESPONSE_BUFFER_SIZE];

    // Nullify response buffer
    memset(http_response, 0, sizeof(http_response));

    nsapi_size_t remaining_bytes = HTTP_RESPONSE_BUFFER_SIZE;
    nsapi_size_or_error_t received_bytes = 0;

    // Loop as long as there are more data to read,
    // we might not read all in one call to recv()
    while (remaining_bytes > 0) {
      nsapi_size_or_error_t result =
          socket.recv(http_response + received_bytes, remaining_bytes);

      // Negative return values from recv() are errors
      if (result < 0) {
        received_bytes = result;
        break;
      } else {
        printf("Received %d bytes\n", result);
      }

      // If the result is 0 there are no more bytes to read
      if (result == 0) {
        break;
      }

      received_bytes += result;
      remaining_bytes -= result;
    }

    if (received_bytes < 0) {
      printf("Receive HTTP respons failed with error code: %d\n",
             received_bytes);
      continue;
    }

    printf("\nReceived %d bytes with HTTP status code: %.*s\n", received_bytes,
           strstr(http_response, "\n") - http_response, http_response);

    // Change JSON data just for testing purpose
    value1 += (128 - (rand() % 256)) / 10.0;
    value2 += (128 - (rand() % 256)) / 10;
  }
}