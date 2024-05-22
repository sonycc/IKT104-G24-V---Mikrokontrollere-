
/* 

    * @file startup.cpp
    * @author SondreKK

 */

#include "mbed.h"
#include <iostream>
#include <cstdio>
#include <ostream>
#include <string>
#include "json.hpp"

#include "startup.h"


using json = nlohmann::json;


NetworkInterface* getWIFI(){
    

    // Get pointer to default network interface
    NetworkInterface *network = nullptr;



    do {
        printf("Get pointer to default network interface...\n");
        network = NetworkInterface::get_default_instance();

        if (!network) {
        printf("Failed to get default network interface\n");
        }

        ThisThread::sleep_for(1s);
    } while (network == nullptr);


    nsapi_size_or_error_t result;

    do {
        printf("Connecting to the network...\n");
        result = network->connect();

        if (result != NSAPI_ERROR_OK) {
        printf("Failed to connect to network: %d\n", result);
        }
        ThisThread::sleep_for(1s);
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

    return network;
}


int getUNIXTime(NetworkInterface *network){


    nsapi_size_or_error_t result;
    SocketAddress address;

    do {

        TCPSocket socket;

        // Configure timeout on socket receive
        // (returns NSAPI_ERROR_WOULD_BLOCK on timeout)
        socket.set_timeout(500);

        result = socket.open(network);

        if (result != NSAPI_ERROR_OK) {
            printf("Failed to open TCPSocket: %d\n", result);
            continue;
        }

        const char host[] = "www.worldtimeapi.org";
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
        const char http_request[] = "GET /api/ip HTTP/1.1\r\n"
                                    "Host: www.worldtimeapi.org\r\n"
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
            printf("Failed to read the HTTP response: %d\n", received_bytes);
            continue;
        }

        printf("\nReceived %d bytes with HTTP status code: %.*s\n", received_bytes,
            strstr(http_response, "\n") - http_response, http_response);

        // Take a look at the complete response, but before doing
        // so make sure we have a null-terminated string
        http_response[received_bytes] = '\0';
        printf("\nThe complete HTTP GET response:\n%s\n", http_response);


            // Find the position where the JSON content starts
    char* json_start = strstr(http_response, "{");
    if (json_start == nullptr) {
        printf("JSON content not found in the HTTP response\n");
        return 0;
    }

    // Parse JSON content
    
        json jsonData = json::parse(json_start);

        
        //int unixtime;
        //unixtime = jsonData["unixtime"];


        int unixtime = jsonData["unixtime"];
        string UNIXoffsetString = jsonData["utc_offset"];

        int UNIXoffset = getUNIXoffset(UNIXoffsetString);

        cout << unixtime << endl;
        printf("test");

        set_time(unixtime+UNIXoffset);

        
        return unixtime;
    
    } while (true);

}

void startupScreen(DFRobot_RGBLCD1602& lcd, float lat, float lon, char city[100], int unix){


            char unixString[15];
            sprintf(unixString, "%d", unix);

    
            //reset display and print unix time
            lcd.home();
            lcd.printf("UNIX TIME");
            lcd.setCursor(0, 1);

            if (unix == 0){
                printf("Error getting unix time");
                lcd.printf("ERROR");
            }
            lcd.printf(unixString);
            ThisThread::sleep_for(2s);

            //restet display and print coords
            lcd.clear();
            lcd.home();

            lcd.printf("Lat : %.4f", lat);
            lcd.setCursor(0, 1);
            lcd.printf("Long: %.4f", lon);
            ThisThread::sleep_for(10s);


            //reset the display and display the city
            lcd.clear();
            lcd.home();
            
            lcd.printf("City:");
            lcd.setCursor(0, 1);
            lcd.printf(city);
            

            ThisThread::sleep_for(2s);


            return;
}


int getUNIXoffset(string offsetString){
    int offset;



    

    // Extract the sign
    char sign = offsetString[0];

    // Extract the hours and minutes as integers
    int hours = std::atoi(offsetString.substr(1, 2).c_str());
    int minutes = std::atoi(offsetString.substr(4, 2).c_str());

    // Convert hours and minutes to seconds
    offset = (hours * 3600) + (minutes * 60);

    // Adjust the sign
    if (sign == '-') {
        offset = -offset;
    }

    


    return offset;
}