


#include "weather.h"

#include "helperFuncs.h"
#include <cstdio>
#include <utility>


using json = nlohmann::json;



const char root_ca[] = 
    "-----BEGIN CERTIFICATE-----\n"
    "MIIF3jCCA8agAwIBAgIQAf1tMPyjylGoG7xkDjUDLTANBgkqhkiG9w0BAQwFADCB\n"
    "iDELMAkGA1UEBhMCVVMxEzARBgNVBAgTCk5ldyBKZXJzZXkxFDASBgNVBAcTC0pl\n"
    "cnNleSBDaXR5MR4wHAYDVQQKExVUaGUgVVNFUlRSVVNUIE5ldHdvcmsxLjAsBgNV\n"
    "BAMTJVVTRVJUcnVzdCBSU0EgQ2VydGlmaWNhdGlvbiBBdXRob3JpdHkwHhcNMTAw\n"
    "MjAxMDAwMDAwWhcNMzgwMTE4MjM1OTU5WjCBiDELMAkGA1UEBhMCVVMxEzARBgNV\n"
    "BAgTCk5ldyBKZXJzZXkxFDASBgNVBAcTC0plcnNleSBDaXR5MR4wHAYDVQQKExVU\n"
    "aGUgVVNFUlRSVVNUIE5ldHdvcmsxLjAsBgNVBAMTJVVTRVJUcnVzdCBSU0EgQ2Vy\n"
    "dGlmaWNhdGlvbiBBdXRob3JpdHkwggIiMA0GCSqGSIb3DQEBAQUAA4ICDwAwggIK\n"
    "AoICAQCAEmUXNg7D2wiz0KxXDXbtzSfTTK1Qg2HiqiBNCS1kCdzOiZ/MPans9s/B\n"
    "3PHTsdZ7NygRK0faOca8Ohm0X6a9fZ2jY0K2dvKpOyuR+OJv0OwWIJAJPuLodMkY\n"
    "tJHUYmTbf6MG8YgYapAiPLz+E/CHFHv25B+O1ORRxhFnRghRy4YUVD+8M/5+bJz/\n"
    "Fp0YvVGONaanZshyZ9shZrHUm3gDwFA66Mzw3LyeTP6vBZY1H1dat//O+T23LLb2\n"
    "VN3I5xI6Ta5MirdcmrS3ID3KfyI0rn47aGYBROcBTkZTmzNg95S+UzeQc0PzMsNT\n"
    "79uq/nROacdrjGCT3sTHDN/hMq7MkztReJVni+49Vv4M0GkPGw/zJSZrM233bkf6\n"
    "c0Plfg6lZrEpfDKEY1WJxA3Bk1QwGROs0303p+tdOmw1XNtB1xLaqUkL39iAigmT\n"
    "Yo61Zs8liM2EuLE/pDkP2QKe6xJMlXzzawWpXhaDzLhn4ugTncxbgtNMs+1b/97l\n"
    "c6wjOy0AvzVVdAlJ2ElYGn+SNuZRkg7zJn0cTRe8yexDJtC/QV9AqURE9JnnV4ee\n"
    "UB9XVKg+/XRjL7FQZQnmWEIuQxpMtPAlR1n6BB6T1CZGSlCBst6+eLf8ZxXhyVeE\n"
    "Hg9j1uliutZfVS7qXMYoCAQlObgOK6nyTJccBz8NUvXt7y+CDwIDAQABo0IwQDAd\n"
    "BgNVHQ4EFgQUU3m/WqorSs9UgOHYm8Cd8rIDZsswDgYDVR0PAQH/BAQDAgEGMA8G\n"
    "A1UdEwEB/wQFMAMBAf8wDQYJKoZIhvcNAQEMBQADggIBAFzUfA3P9wF9QZllDHPF\n"
    "Up/L+M+ZBn8b2kMVn54CVVeWFPFSPCeHlCjtHzoBN6J2/FNQwISbxmtOuowhT6KO\n"
    "VWKR82kV2LyI48SqC/3vqOlLVSoGIG1VeCkZ7l8wXEskEVX/JJpuXior7gtNn3/3\n"
    "ATiUFJVDBwn7YKnuHKsSjKCaXqeYalltiz8I+8jRRa8YFWSQEg9zKC7F4iRO/Fjs\n"
    "8PRF/iKz6y+O0tlFYQXBl2+odnKPi4w2r78NBc5xjeambx9spnFixdjQg3IM8WcR\n"
    "iQycE0xyNN+81XHfqnHd4blsjDwSXWXavVcStkNr/+XeTWYRUc+ZruwXtuhxkYze\n"
    "Sf7dNXGiFSeUHM9h4ya7b6NnJSFd5t0dCy5oGzuCr+yDZ4XUmFF0sbmZgIn/f3gZ\n"
    "XHlKYC6SQK5MNyosycdiyA5d9zZbyuAlJQG03RoHnHcAP9Dc1ew91Pq7P8yF1m9/\n"
    "qS3fuQL39ZeatTXaw2ewh0qpKJ4jjv9cJ2vhsE/zB+4ALtRZh8tSQZXq9EfX7mRB\n"
    "VXyNWQKV3WKdwrnuWih0hKWbt5DHDAff9Yk2dDLWKMGwsAvgnEzDHNb842m1R0aB\n"
    "L6KCq9NjRHDEjf8tM7qtj3u1cIiuPhnPQCjY/MiQu12ZIvVS5ljFH4gxQ+6IHdfG\n"
    "jjxDah2nGN59PRbxYvnKkKj9\n"
    "-----END CERTIFICATE-----\n";




json getWeatherGPS(NetworkInterface *network, float lat, float lon){



    nsapi_size_or_error_t result;
    SocketAddress address;


    do {

        TLSSocket socket;
    

        // Configure timeout on socket receive
        // (returns NSAPI_ERROR_WOULD_BLOCK on timeout)
        socket.set_timeout(500);




        result = socket.set_root_ca_cert(root_ca);
        if (result != NSAPI_ERROR_OK) {
            printf("Failed to set root CA certificate: %d\n", result);
            return json();
        }


        result = socket.open(network);

        if (result != NSAPI_ERROR_OK) {
            printf("Failed to open TCPSocket: %d\n", result);
            continue;
        }

        const char host[] = "api.met.no";
        result = network->gethostbyname(host, &address);

        if (result != NSAPI_ERROR_OK) {
            printf("Failed to get IP address of host %s: %d\n", host, result);
            continue;
        }

        printf("IP address of server %s is %s\n", host, address.get_ip_address());

        // Set server TLS port number
        address.set_port(443);

        // Connect to server at the given address
        result = socket.connect(address);

        // Check result
        if (result != NSAPI_ERROR_OK) {
            printf("Failed to connect to server at %s: %d\n", host, result);
            continue;
        }

        printf("Successfully connected to server %s\n", host);


        char http_request[1000];

        snprintf(http_request, sizeof(http_request),
            "GET /weatherapi/locationforecast/2.0/mini?lat=%.4f&lon=%.4f HTTP/1.1\r\n"
            "Host: api.met.no\r\n"
            "user-Agent: User-Agent: Mozilla/5.0\r\n"
            "Connection: close\r\n"
             "\r\n", lat, lon);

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



        /*      Due to the size of the HTTP response + JSON this is not possible to do using the MBED as it will run out of memory.


                    // Find the position where the JSON content starts
            char* json_start = strstr(http_response, "{");
            if (json_start == nullptr) {
                printf("JSON content not found in the HTTP response\n");
                return json();
            }


            // Parse JSON content

            printf("before parse\n");
            json jsonData = json::parse(json_start);
            printf("after parse\n");
        *///    Instead we will need to do it using search and substring features


    // Convert char array to string
    string httpResponseString(http_response, strlen(http_response));

    int datastart = httpResponseString.find("[{");
    int responselenght = httpResponseString.length();

    //Trunkate the weather string to begin at the data, removing the metadata
    string truncatedHttpResponse = httpResponseString.substr(datastart, (datastart-responselenght));


    // Search for air temperature
    string airTempStr = "\"air_temperature\":";
    int airTempLength = airTempStr.length();
    int airTempPos = truncatedHttpResponse.find(airTempStr);
    int airTempEndPos = truncatedHttpResponse.find(",", airTempPos);
    string airTempValue = truncatedHttpResponse.substr( airTempPos + airTempLength,
                                                        airTempEndPos - airTempPos - airTempLength);

    // Search for symbol code
    string symbolCodeStr = "\"symbol_code\":\"";
    int symbolCodeLenght = symbolCodeStr.length();
    int symbolCodePos = truncatedHttpResponse.find(symbolCodeStr);
    int symbolCodeEndPos = truncatedHttpResponse.find("\"", symbolCodePos + symbolCodeLenght);
    string symbolCodeValue = truncatedHttpResponse.substr(  symbolCodePos + symbolCodeLenght,
                                                            symbolCodeEndPos - symbolCodePos - symbolCodeLenght);


    json jsonData;  //init the Json object
    //put the data in the object
    jsonData["temperature"] = airTempValue;
    jsonData["weather"] = weatherConditionToString(symbolCodeValue);

    return jsonData;

    
    } while (true);

    //need this because IDE complains sometimes and i can't be bothered to fix the while(true) right meow :3
    return json();
}


json getCoordsFromLocation(NetworkInterface *network, char city[100]) {

    nsapi_size_or_error_t result;
    SocketAddress address;

     do {
        TCPSocket socket;

        socket.set_timeout(500);

        result = socket.open(network);

        if (result != NSAPI_ERROR_OK) {
            printf("Failed to open TCPSocket: %d\n", result);
            continue;
        }

        const char host[] = "api.openweathermap.org";
        result = network->gethostbyname(host, &address);

        if (result != NSAPI_ERROR_OK) {
            printf("Failed to get IP address of host %s: %d\n", host, result);
            continue;
        }

        printf("IP address of server %s is %s\n", host, address.get_ip_address());

        address.set_port(80);

        result = socket.connect(address);

        if (result != NSAPI_ERROR_OK) {
            printf("Failed to connect to server at %s: %d\n", host, result);
            continue;
        }

        printf("Successfully connected to server %s\n", host);

    char http_request[1000];  // Make sure this buffer is large enough to hold the formatted string

        // Create HTTP request
        snprintf(http_request, sizeof(http_request),
             "GET /geo/1.0/direct?q=%s&limit=1&appid=8eba64d4fd45595bcd4294a52660f57d HTTP/1.1\r\n"
             "Host: api.openweathermap.org\r\n"
             "Connection: close\r\n"
             "\r\n", city);

        nsapi_size_t bytes_to_send = strlen(http_request);
        nsapi_size_or_error_t sent_bytes = 0;

        printf("\nSending message: \n%s", http_request);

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

        static constexpr size_t HTTP_RESPONSE_BUF_SIZE = 10000;

        static char http_response[HTTP_RESPONSE_BUF_SIZE + 1];
        
        memset(http_response, 0, sizeof(http_response));

        nsapi_size_t remaining_bytes = HTTP_RESPONSE_BUF_SIZE;
        nsapi_size_or_error_t received_bytes = 0;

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

        printf("hei");


        printf("\nThe complete HTTP GET response:\n%s\n", http_response);
        printf("heu");

            // Find the position where the JSON content starts


        printf("Gris");


             // Find the position where the JSON content starts
    char* json_start = strstr(http_response, "{");
    if (json_start == nullptr) {
        printf("JSON content not found in the HTTP response\n");
        return json();
    }

    // Find the end of the JSON content
    char* json_end = strrchr(json_start, ']');
    if (json_end == nullptr) {
        printf("Ending brace not found in the JSON content\n");
        return json();
    }

    // Remove the last character by replacing it with a null terminator
    if (json_end > json_start) {
        *json_end = '\0';
    }

    cout << json_start << endl;



            json jsonData = json::parse(json_start);

            return jsonData;



     }while (true);

} 

void displayWeather(DFRobot_RGBLCD1602& lcd, string temp, string weather) {
    lcd.clear();

    lcd.setCursor(0, 1);
    lcd.printf(temp.c_str());
    lcd.printf("  Celsius");

    if (weather.length() > 16) {
        for (int i = 0; i < weather.length()-15; i++) {
            lcd.home();
            lcd.printf("%s", weather.substr(i,16).c_str());
            ThisThread::sleep_for(1s);
        }
    }else {
        lcd.home();
        lcd.printf(weather.c_str());
    }

    ThisThread::sleep_for(10s);




}

void updateWeather(DFRobot_RGBLCD1602& lcd,NetworkInterface *network, float lat, float lon) {


    time_t now;



    while (true) {

        now = time(NULL);


        lcd.clear();
        lcd.home();
        lcd.printf("Fetching Weather...");
        json weatherData = getWeatherGPS(network, lat, lon);

        string temp = weatherData["temperature"];
        string weather = weatherData["weather"];


        while (now+900 > time(NULL) ) {
            displayWeather(lcd, temp, weather);
        }
    }
}