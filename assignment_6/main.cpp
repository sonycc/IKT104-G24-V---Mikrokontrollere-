/**
* @file   main.cpp
* @author Ken Henry Andersen
* @brief  HTTP GET example.
*/

#include "mbed.h"
#include <iostream>
#include <cstdio>
#include "json.hpp"

#define WAIT_TIME_MS 500ms
#define DISCO_BLUE_BUTTON PC_13


using json = nlohmann::json;

static bool make_a_http_request = false;

static void blue_button_interrupt_cb() { make_a_http_request = true; }

int main() {
DigitalOut rled(LED1);                           // GPIO PA_5
InterruptIn button(DISCO_BLUE_BUTTON, PullNone); // External pull-up

button.fall(blue_button_interrupt_cb);

std::vector<std::string> http_responses;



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

    const char host[] = "www.mocky.io";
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
    const char http_request[] = "GET /v3/8dc9d952-8937-4eec-978b-40bc0a5daba1 HTTP/1.1\r\n"
                                "Host: www.mocky.io\r\n"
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

    // Loop as long as there are more data to read,
    // we might not read all in one call to recv()
    while (remaining_bytes > 0) {
      nsapi_size_or_error_t result = socket.recv(http_response + received_bytes, std::min<size_t>(remaining_bytes, 100));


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

    if (received_bytes % 100 == 0 || result == 0) {
        http_responses.push_back(std::string(http_response, received_bytes));
        received_bytes = 0;
      }
    }

    if (received_bytes < 0) {
    printf("Failed to read the HTTP response: %d\n", received_bytes);
    continue;
    }

    printf("\nReceived %d bytes with HTTP status code: %.*s\n", received_bytes,
        strstr(http_response, "\n") - http_response, http_response);

    // Take a look at the complete response, but before doing
    // so make sure we have a null-terminated string
    http_response[received_bytes] = '\0';


    // Loop through the vector and print each stored response
    for (const auto& response : http_responses) {
    printf("\nReceived %d bytes with HTTP status code: %.*s\n", response.size(),
            strstr(response.c_str(), "\n") - response.c_str(), response.c_str());


    printf("\nThe complete HTTP GET response:\n%s\n", response.c_str());


    json parsed_response = json::parse(response);



                // Check if parsing was successful
    if (parsed_response.is_discarded()) {
        printf("Error parsing JSON: Invalid JSON format.\n");
    } else {
        // Access and print first name, last name, and age
        std::string firstName = parsed_response["first name"];
        std::string lastName = parsed_response["last name"];
        int age = parsed_response["age"];


        printf("\nParsed JSON Data:\n");
        printf("First Name: %s\n", firstName.c_str());
        printf("Last Name: %s\n", lastName.c_str());
        printf("Age: %d\n", age);
    }
    }
}
}