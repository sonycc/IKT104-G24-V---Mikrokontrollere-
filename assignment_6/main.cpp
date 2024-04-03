#include "mbed.h"
#include <iostream>
#include <cstdio>
#include "json.hpp"
#include <string>



using json = nlohmann::json;

#define WAIT_TIME_MS 500ms
#define DISCO_BLUE_BUTTON PC_13

static bool make_a_http_request = false;

static void blue_button_interrupt_cb() { make_a_http_request = true; }

int main() {
  DigitalOut rled(LED1);                           // GPIO PA_5
  InterruptIn button(DISCO_BLUE_BUTTON, PullNone); // External pull-up

  button.fall(blue_button_interrupt_cb);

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

    if (result != NSAPI_ERROR_OK) {
      printf("Failed to connect to network: %d\n", result);
    }
  } while (result != NSAPI_ERROR_OK);

  SocketAddress address;

  do {
    printf("Get local IP address...\n");
    result = network->get_ip_address(&address);

    if (result != NSAPI_ERROR_OK) {
      printf("Failed to get local IP address: %d\n", result);
    }
  } while (result != NSAPI_ERROR_OK);

  printf("Connected to WLAN and got IP address %s\n", address.get_ip_address());

  while (true) {
    rled = !rled; // Toggle "running" LED
    ThisThread::sleep_for(WAIT_TIME_MS);

    if (!make_a_http_request) {
      continue;
    }

    make_a_http_request = false;

    TCPSocket socket;

    // Configure timeout on socket receive
    // (returns NSAPI_ERROR_WOULD_BLOCK on timeout)
    socket.set_timeout(500);

    result = socket.open(network);

    if (result != NSAPI_ERROR_OK) {
      printf("Failed to open TCPSocket: %d\n", result);
      continue;
    }

    const char host[] = "ikt104.andersenitc.no";
    result = network->gethostbyname(host, &address);

    if (result != NSAPI_ERROR_OK) {
      printf("Failed to get IP address of host %s: %d\n", host, result);
      continue;
    }

    printf("IP address of server %s is %s\n", host, address.get_ip_address());

    // Set server TCP port number
    address.set_port(80);

    // Connect to server at the given address
    result = socket.connect(address);

    // Check result
    if (result != NSAPI_ERROR_OK) {
      printf("Failed to connect to server at %s: %d\n", host, result);
      continue;
    }

    printf("Successfully connected to server %s\n", host);

    // Create HTTP request
    const char http_request[] = "GET /index.json HTTP/1.1\r\n"
                                "Host: ikt104.andersenitc.no\r\n"
                                "Connection: close\r\n"
                                "\r\n";

    // The request might not be fully sent in one go,
    // so keep track of how much we have sent
    nsapi_size_t bytes_to_send = strlen(http_request);
    nsapi_size_or_error_t sent_bytes = 0;

    printf("\nSending message: \n%s", http_request);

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
      printf("Failed to send HTTP request: %d\n", sent_bytes);
      continue;
    }

    printf("Complete message sent\n");

    // Define excpected maximum size of HTTP response
    static constexpr size_t HTTP_RESPONSE_BUF_SIZE = 2000;

    // The respone needs to be stored in memory. The memory object is called a
    // buffer. If you make this buffer static it will be placed in bss (memory
    // for global and static variables) and won't use the main thread stack
    // memory
    static char http_response[HTTP_RESPONSE_BUF_SIZE + 1]; // Plus 1 for '\0'

    // Nullify response buffer
    memset(http_response, 0, sizeof(http_response));

    nsapi_size_t remaining_bytes = HTTP_RESPONSE_BUF_SIZE;
    nsapi_size_or_error_t received_bytes = 0;

    // Define the chunk size
    constexpr size_t CHUNK_SIZE = 100;
    char chunk[CHUNK_SIZE + 1]; // Plus 1 for '\0'

    // Loop as long as there are more data to read,
    // we might not read all in one call to recv()
    while (remaining_bytes > 0) {
        nsapi_size_or_error_t result = socket.recv(chunk, CHUNK_SIZE);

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

        // Null-terminate the chunk
        chunk[result] = '\0';

        // Print the chunk
        printf("%s", chunk);

        // Store the chunk in the response buffer
        strcat(http_response, chunk);

        // Check if there are more data to read
        remaining_bytes -= result;

        // Check if we have received the complete response
        if (remaining_bytes <= 0) {
            break;
        }

        // Print separation between chunks
        printf("...\n");
    }

    // Print a newline to separate chunks from the complete response
    printf("\n");

    // Print the complete response
    printf("\nThe complete HTTP GET response:\n%s\n", http_response);



    // Find the position where the JSON content starts
    char* json_start = strstr(http_response, "{");
    if (json_start == nullptr) {
        printf("JSON content not found in the HTTP response\n");
        return 1;
    }

    // Parse JSON content
    
        json jsonData = json::parse(json_start);
        
        // Print out first name, last name, and age
        string firstName = jsonData["first name"];
        string lastName = jsonData["last name"];
        int age = jsonData["age"];

        printf("First Name: %s\n", firstName.c_str());
        printf("Last Name: %s\n", lastName.c_str());
        printf("Age: %d\n", age);
  }
}