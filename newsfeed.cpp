#include "mbed.h"
#include <iostream>
#include <cstdio>
#include "json.hpp"
#include "newsfeed.h"
#include "DFRobot_RGBLCD1602.h"
#include "tinyxml2.h"



json getNewsFeed(NetworkInterface *network) {
    nsapi_size_or_error_t result;
    SocketAddress address;

    TCPSocket socket;

    socket.set_timeout(500);
    result = socket.open(network);

    if (result != NSAPI_ERROR_OK) {
        printf("Failed to open TCPSocket: %d\n", result);
        return json();
    }

    const char host[] = "feeds.bbci.co.uk";
    result = network->gethostbyname(host, &address);

    if (result != NSAPI_ERROR_OK) {
        printf("Failed to get IP address of host %s: %d\n", host, result);
        return json();
    }

    printf("IP address of server %s is %s\n", host, address.get_ip_address());
    address.set_port(80);

    result = socket.connect(address);

    if (result != NSAPI_ERROR_OK) {
        printf("Failed to connect to server at %s: %d\n", host, result);
        return json();
    }

    printf("Successfully connected to server %s\n", host);

    const char http_request[] = "GET /news/world/rss.xml HTTP/1.1\r\n"
                                "Host: feeds.bbci.co.uk\r\n"
                                "User-Agent: Mozilla/5.0\r\n"
                                "Connection: close\r\n"
                                "\r\n";

    nsapi_size_t bytes_to_send = strlen(http_request);
    nsapi_size_or_error_t sent_bytes = 0;

    printf("\nSending message: \n%s", http_request);

    while (bytes_to_send) {
        sent_bytes = socket.send(http_request + sent_bytes, bytes_to_send);

        if (sent_bytes < 0) {
            printf("Failed to send HTTP request: %d\n", sent_bytes);
            return json();
        } else {
            printf("Sent %d bytes\n", sent_bytes);
        }

        bytes_to_send -= sent_bytes;
    }

    printf("Complete message sent\n");

    static constexpr size_t HTTP_RESPONSE_BUF_SIZE = 20000;
    static char http_response[HTTP_RESPONSE_BUF_SIZE + 1];

    memset(http_response, 0, sizeof(http_response));

    nsapi_size_t remaining_bytes = HTTP_RESPONSE_BUF_SIZE;
    nsapi_size_or_error_t received_bytes = 0;

    while (remaining_bytes > 0) {
        nsapi_size_or_error_t result = socket.recv(http_response + received_bytes, remaining_bytes);

        if (result < 0) {
            printf("Failed to read the HTTP response: %d\n", result);
            return json();
        } else {
            printf("Received %d bytes\n", result);
        }

        if (result == 0) {
            break;
        }

        received_bytes += result;
        remaining_bytes -= result;
    }

    printf("\nReceived %d bytes with HTTP status code: %.*s\n\n", received_bytes,
           strstr(http_response, "\n") - http_response, http_response);

    http_response[received_bytes] = '\0';
    //printf("\nThe complete HTTP GET response:\n%s\n", http_response);

    char *json_start = strstr(http_response, "{\"status");
    if (json_start == nullptr) {
        printf("JSON content not found in the HTTP response\n");
        return json();
    }

    json jsonData = json::parse(json_start);
    return jsonData;
}

void printTitles(const json &jsonData, DFRobot_RGBLCD1602& lcd) {
    if (jsonData.contains("articles")) {
        for (const auto &article : jsonData["articles"]) {
            if (article.contains("title")) {
                std::string title = article["title"].get<std::string>();
                printf("%s\n\n", title.c_str());

                lcd.clear();
                lcd.init();
                lcd.display();

                // Display the first 16 characters of the title
                std::string displayText = title.substr(0, 16);
                lcd.printf("%s", displayText.c_str());
                ThisThread::sleep_for(250ms);

                // Scroll the title to the right
                for (size_t i = 1; i <= title.length() - 16; ++i) {
                    lcd.clear();
                    displayText = title.substr(i, 16);
                    lcd.printf("%s", displayText.c_str());
                    ThisThread::sleep_for(250ms);
                }

                ThisThread::sleep_for(1s);
            }
        }
    }
}