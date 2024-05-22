#include "mbed.h"
#include <iostream>
#include <cstdio>
#include "TLSSocket.h"
#include "DFRobot_RGBLCD1602.h"
#include <string> // Include the string header



// Root CA certificate for feeds.bbci.co.uk
const char root_ca[] = 
   "-----BEGIN CERTIFICATE-----\n"
   "MIIDAjCCAomgAwIBAgINAe5fIpVCSQX5AZGo3DAKBggqhkjOPQQDAzBQMSQwIgYD\n"
   "VQQLExtHbG9iYWxTaWduIEVDQyBSb290IENBIC0gUjUxEzARBgNVBAoTCkdsb2Jh\n"
   "bFNpZ24xEzARBgNVBAMTCkdsb2JhbFNpZ24wHhcNMTgxMTIxMDAwMDAwWhcNMjgx\n"
   "MTIxMDAwMDAwWjBQMQswCQYDVQQGEwJCRTEZMBcGA1UEChMQR2xvYmFsU2lnbiBu\n"
   "di1zYTEmMCQGA1UEAxMdR2xvYmFsU2lnbiBFQ0MgT1YgU1NMIENBIDIwMTgwdjAQ\n"
   "BgcqhkjOPQIBBgUrgQQAIgNiAATDoRGNZSPhluG7q6bQA11PTe0ZD/xx44QlFam1\n"
   "BM4eLeN+wfgwalsbkjzARCM9si/fnQeKNtKAlgNmNOHTmV3VfwGbocj6+22HVWZu\n"
   "VeX/VeIGoWh1u7Lja/NDE7RsXaCjggEpMIIBJTAOBgNVHQ8BAf8EBAMCAYYwEgYD\n"
   "VR0TAQH/BAgwBgEB/wIBADAdBgNVHQ4EFgQUWHuOdSr+YYCqkEABrtboB0ZuP0gw\n"
   "HwYDVR0jBBgwFoAUPeYpSJvqB8ohREom3m7e0oPQn1kwPgYIKwYBBQUHAQEEMjAw\n"
   "MC4GCCsGAQUFBzABhiJodHRwOi8vb2NzcDIuZ2xvYmFsc2lnbi5jb20vcm9vdHI1\n"
   "MDYGA1UdHwQvMC0wK6ApoCeGJWh0dHA6Ly9jcmwuZ2xvYmFsc2lnbi5jb20vcm9v\n"
   "dC1yNS5jcmwwRwYDVR0gBEAwPjA8BgRVHSAAMDQwMgYIKwYBBQUHAgEWJmh0dHBz\n"
   "Oi8vd3d3Lmdsb2JhbHNpZ24uY29tL3JlcG9zaXRvcnkvMAoGCCqGSM49BAMDA2cA\n"
   "MGQCMC4lzZGQw5mpNZBmztq8huxKf9/tRUJ5yLI4q6YU+i2fjF2FRBNA64EBmljA\n"
   "7dkSOwIwL9qYB0APhsLmV0LhknrzHZVvtqzg7NQaIV18BEIDZQgK3gjxYzADjHSH\n"
   "5uk4mCdW\n"
   "-----END CERTIFICATE-----\n";

void fetchRSS(NetworkInterface *network, DFRobot_RGBLCD1602& lcd) {

    lcd.clear();

    lcd.printf("Fetching news...");
    nsapi_size_or_error_t result;
    SocketAddress address;

    TLSSocket socket;
    socket.set_timeout(500);

    // Set the root CA certificate
    result = socket.set_root_ca_cert(root_ca);
    if (result != NSAPI_ERROR_OK) {
        printf("Failed to set root CA certificate: %d\n", result);
        return;
    }

    result = socket.open(network);
    if (result != NSAPI_ERROR_OK) {
        printf("Failed to open TLSSocket: %d\n", result);
        return;
    }

    const char host[] = "feeds.bbci.co.uk";
    result = network->gethostbyname(host, &address);
    if (result != NSAPI_ERROR_OK) {
        printf("Failed to get IP address of host %s: %d\n", host, result);
        return;
    }

    printf("IP address of server %s is %s\n", host, address.get_ip_address());
    address.set_port(443);  // Use port 443 for HTTPS

    result = socket.connect(address);
    if (result != NSAPI_ERROR_OK) {
        printf("Failed to connect to server at %s: %d\n", host, result);
        return;
    }

    printf("Successfully connected to server %s\n", host);

    // Now you can send your HTTP request to fetch the RSS feed
    const char request[] = "GET /news/rss.xml HTTP/1.1\r\n"
                           "Host: feeds.bbci.co.uk\r\n"
                           "Connection: close\r\n\r\n";

    result = socket.send(request, sizeof(request) - 1);
    if (result < 0) {
        printf("Failed to send request: %d\n", result);
        socket.close();
        return;
    }

    printf("Request sent successfully\n");

    static char buffer[1024];  // Use a smaller, static buffer
    static char response[4096];  // Static response buffer
    size_t response_len = 0;

    while ((result = socket.recv(buffer, sizeof(buffer) - 1)) > 0) {
        if (response_len + result < sizeof(response) - 1) {
            memcpy(response + response_len, buffer, result);
            response_len += result;
        } else {
            printf("Response buffer overflow\n");
            break;
        }
    }

    if (result != NSAPI_ERROR_OK && result != 0) {
        printf("Failed to receive response: %d\n", result);
    }

    socket.close();

    std::string response_str(response, response_len);  // Assume this contains your full RSS feed

    lcd.clear();
    lcd.init();

    // Extract and display the publisher name from the channel title
    std::string publisherName = "BBC News";  // Default if not found
    size_t channel_start = response_str.find("<channel>");
    if (channel_start != std::string::npos) {
        size_t title_start = response_str.find("<title>", channel_start);
        if (title_start != std::string::npos) {
            title_start += 7;  // Move past the "<title>" tag
            size_t title_end = response_str.find("</title>", title_start);
            if (title_end != std::string::npos) {
                publisherName = response_str.substr(title_start, title_end - title_start);
                size_t cdata_start = publisherName.find("<![CDATA[");
                if (cdata_start != std::string::npos) {
                    size_t cdata_end = publisherName.find("]]>", cdata_start);
                    publisherName = publisherName.substr(cdata_start + 9, cdata_end - (cdata_start + 9));
                }
            }
        }
    }

    // Parse the RSS feed for titles and display them
    size_t item_start = 0, item_title_start, item_title_end;
    while ((item_start = response_str.find("<item>", item_start)) != std::string::npos) {
        item_title_start = response_str.find("<title>", item_start);
        if (item_title_start == std::string::npos) break;
        item_title_start += 16;  // Move past "<title>" and CDATA if present
        item_title_end = response_str.find("</title>", item_title_start);
        if (item_title_end == std::string::npos) break;

        std::string title = response_str.substr(item_title_start, (item_title_end - item_title_start) - 3);
        printf("%s\n", title.c_str());

        lcd.clear();
        lcd.setCursor(0, 0); // Redraw the publisher name at the top
        lcd.printf("%s", publisherName.c_str());
        lcd.setCursor(0, 1); // Set cursor for news title below the publisher name

        // Display the first 16 characters of the title
        std::string displayText = title.substr(0, 16);
        lcd.printf("%s", displayText.c_str());
        ThisThread::sleep_for(std::chrono::milliseconds(500));

        // Scroll the title if longer than 16 characters
        for (size_t i = 1; i <= title.length() - 16; ++i) {
            lcd.clear();
            lcd.setCursor(0, 0);  // Redraw the publisher name at the top after clearing
            lcd.printf("%s", publisherName.c_str());
            lcd.setCursor(0, 1);  // Ensure the text stays underneath the publisher name
            displayText = title.substr(i, 16);
            lcd.printf("%s", displayText.c_str());
            ThisThread::sleep_for(std::chrono::milliseconds(500));
        }

        ThisThread::sleep_for(std::chrono::milliseconds(1000));  // Pause before the next title
        item_start = item_title_end;  // Move to the next item
    }
   
}