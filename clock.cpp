
/* 

    * @file startup.cpp
    * @author SondreKK

 */
 
#include "clock.h"
#include <iostream>
#include <cstdio>
#include <cstring>
#include <ctime>
#include "json.hpp"
#include "mbed.h"



using json = nlohmann::json;



// Helper function to convert month abbreviation to month number
int monthToNumber(const std::string& month) {
    static const std::string months[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                         "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    for (int i = 0; i < 12; i++) {
        if (months[i] == month) return i;
    }
    return -1;  // Default case if not found
}

// Manually parse date and time from the HTTP header format "Tue, 14 May 2024 17:51:43 GMT"
time_t parseGMTDate(const std::string& dateString) {
    int day, year, hour, minute, second;
    char monthStr[4], wdayStr[4];
    sscanf(dateString.c_str(), "%3s, %2d %3s %4d %2d:%2d:%2d GMT",
           wdayStr, &day, monthStr, &year, &hour, &minute, &second);

    struct tm tm = {};
    tm.tm_year = year - 1900;  // Year since 1900
    tm.tm_mon = monthToNumber(monthStr);  // Convert month to number
    tm.tm_mday = day;
    tm.tm_hour = hour;
    tm.tm_min = minute;
    tm.tm_sec = second;

    // Calculate time_t from the tm structure, assuming GMT
    return mktime(&tm);  // Note: mktime assumes local time but here we treat it as UTC
}

json GetInfo() {
    NetworkInterface* network = NetworkInterface::get_default_instance();
    if (!network) {
        printf("Failed to get default network interface\n");
        return json();
    }

    if (network->connect() != NSAPI_ERROR_OK) {
        printf("Failed to connect to the network\n");
        return json();
    }

    TCPSocket socket;
    if (socket.open(network) != NSAPI_ERROR_OK) {
        printf("Failed to open socket\n");
        network->disconnect();
        return json();
    }

    const char host[] = "ip-api.com";
    SocketAddress address;
    if (network->gethostbyname(host, &address) != NSAPI_ERROR_OK) {
        printf("Failed to resolve host\n");
        socket.close();
        network->disconnect();
        return json();
    }

    address.set_port(80);
    if (socket.connect(address) != NSAPI_ERROR_OK) {
        printf("Failed to connect to host\n");
        socket.close();
        network->disconnect();
        return json();
    }

    // HTTP GET request
    char http_request[] = "GET /json HTTP/1.1\r\nHost: ip-api.com\r\nConnection: close\r\n\r\n";
    int sent = socket.send(http_request, sizeof(http_request) - 1);
    if (sent <= 0) {
        printf("Failed to send the HTTP request\n");
        socket.close();
        network->disconnect();
        return json();
    }

    // Receive the response
    char buffer[1024];
    int received_bytes = socket.recv(buffer, sizeof(buffer) - 1);
    if (received_bytes <= 0) {
        printf("Failed to receive data\n");
        socket.close();
        network->disconnect();
        return json();
    }
    buffer[received_bytes] = '\0'; // Ensure null termination

    socket.close();
    network->disconnect();

    // Extract Date header
    std::string httpResponse(buffer);
    size_t datePos = httpResponse.find("Date: ");
    if (datePos == std::string::npos) {
        printf("Date header not found in response\n");
        return json();
    }
    std::string dateString = httpResponse.substr(datePos + 6, 29);

    // Parse the date string to a timestamp
    time_t timestamp = parseGMTDate(dateString);

    // Extract JSON part
    size_t jsonPos = httpResponse.find("{");
    if (jsonPos == std::string::npos) {
        printf("JSON data not found in the response\n");
        return json();
    }
    std::string jsonString = httpResponse.substr(jsonPos);
    json jsonData = json::parse(jsonString);

    // Add parsed timestamp to JSON data
    jsonData["timestamp"] = timestamp;

    return jsonData;
}

void updateTimeWithFetchedData() {
    json jsonData = GetInfo();

    if (jsonData.contains("timestamp") && jsonData.contains("offset")) {
        time_t fetchedTime = jsonData["timestamp"];
        int offset = jsonData["offset"];  // Offset is in seconds
        time_t correctedTime = fetchedTime + offset;

        set_time(correctedTime);  // Set the system time to the corrected Unix time

        printf("Time updated to %s", ctime(&correctedTime));
    } else {
        printf("Failed to find required time data in JSON\n");
    }
}