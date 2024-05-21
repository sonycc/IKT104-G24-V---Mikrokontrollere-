#include "mbed.h"
#include <iostream>
#include <cstdio>
#include "json.hpp"
#include "newsfeed.h"

using json = nlohmann::json;

json getNewsFeed() {
    NetworkInterface *network = nullptr;

    // Get default network interface
    while ((network = NetworkInterface::get_default_instance()) == nullptr) {
        printf("Failed to get default network interface\n");
        ThisThread::sleep_for(1s);
    }

    nsapi_size_or_error_t result;

    // Connect to the network
    while ((result = network->connect()) != NSAPI_ERROR_OK) {
        printf("Failed to connect to network: %d\n", result);
        ThisThread::sleep_for(1s);
    }

    SocketAddress address;

    // Get local IP address
    while ((result = network->get_ip_address(&address)) != NSAPI_ERROR_OK) {
        printf("Failed to get local IP address: %d\n", result);
        ThisThread::sleep_for(1s);
    }

    printf("Connected to WLAN and got IP address %s\n", address.get_ip_address());

    TCPSocket socket;
    socket.set_timeout(500);

    if ((result = socket.open(network)) != NSAPI_ERROR_OK) {
        printf("Failed to open TCPSocket: %d\n", result);
        return json();
    }

    const char host[] = "www.newsapi.org";
    if ((result = network->gethostbyname(host, &address)) != NSAPI_ERROR_OK) {
        printf("Failed to get IP address of host %s: %d\n", host, result);
        return json();
    }

    printf("IP address of server %s is %s\n", host, address.get_ip_address());
    address.set_port(80);

    if ((result = socket.connect(address)) != NSAPI_ERROR_OK) {
        printf("Failed to connect to server at %s: %d\n", host, result);
        return json();
    }

    printf("Successfully connected to server %s\n", host);

    const char http_request[] = "GET /v2/top-headlines?country=us&apiKey=5dba11ecd00f46e4b4a7f193b64d1d93 HTTP/1.1\r\n"
                                "Host: newsapi.org\r\n"
                                "Connection: close\r\n"
                                "User-Agent: Mozilla/5.0\r\n"
                                "\r\n";

    nsapi_size_t bytes_to_send = strlen(http_request);
    nsapi_size_or_error_t sent_bytes = 0;

    while (bytes_to_send) {
        sent_bytes = socket.send(http_request + sent_bytes, bytes_to_send);

        if (sent_bytes < 0) {
            printf("Failed to send HTTP request: %d\n", sent_bytes);
            return json();
        }

        bytes_to_send -= sent_bytes;
    }

    printf("Complete message sent\n");

    static constexpr size_t HTTP_RESPONSE_BUF_SIZE = 31000;
    static char http_response[HTTP_RESPONSE_BUF_SIZE + 1];

    memset(http_response, 0, sizeof(http_response));

    nsapi_size_t remaining_bytes = HTTP_RESPONSE_BUF_SIZE;
    nsapi_size_or_error_t received_bytes = 0;

    while (remaining_bytes > 0) {
        result = socket.recv(http_response + received_bytes, remaining_bytes);

        if (result < 0) {
            printf("Failed to read the HTTP response: %d\n", result);
            return json();
        } else if (result == 0) {
            break;
        }

        received_bytes += result;
        remaining_bytes -= result;
    }

    printf("Received %d bytes with HTTP status code: %.*s\n", received_bytes,
        strstr(http_response, "\n") - http_response, http_response);

    http_response[received_bytes] = '\0';
    printf("The complete HTTP GET response:\n%s\n", http_response);

    char* json_start = strstr(http_response, "{");
    if (!json_start) {
        printf("JSON content not found in the HTTP response\n");
        
    }

    json jsonData = json::parse(json_start);
    

    std::cout << "Status: " << jsonData["status"] << std::endl;
    std::cout << "Total Results: " << jsonData["totalResults"] << std::endl;

  

    return jsonData;
}
