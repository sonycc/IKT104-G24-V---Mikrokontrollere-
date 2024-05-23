#include <iostream>
#include <string>
#include <curl/curl.h>
#include <json/json.h>
#include "DFRobot_RGBLCD1602.h"
#include "startup.h" // Assuming this contains getWIFI function declaration

// Write callback for cURL
size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* s) {
    size_t totalSize = size * nmemb;
    s->append((char*)contents, totalSize);
    return totalSize;
}

std::string getWeather(float latitude, float longitude) {
    std::string url = "https://api.met.no/weatherapi/locationforecast/2.0/compact?lat=" + std::to_string(latitude) + "&lon=" + std::to_string(longitude);
    std::string readBuffer;

    if (!getWIFI()) {
        std::cerr << "Network interface not found.\n";
        return "Network error";
    }

    CURL* curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
        CURLcode res = curl_easy_perform(curl);
        if (res != CURLE_OK) {
            std::cerr << "cURL error: " << curl_easy_strerror(res) << std::endl;
            return "Error fetching data";
        }
        curl_easy_cleanup(curl);
    } else {
        return "cURL init error";
    }

    // Parse JSON
    Json::Reader reader;
    Json::Value obj;
    std::string weatherInfo;
    if (reader.parse(readBuffer, obj)) {
        const Json::Value& timeseries = obj["properties"]["timeseries"];
        if (!timeseries.empty()) {
            const Json::Value& data = timeseries[0]["data"]["instant"]["details"];
            weatherInfo = "Temp: " + data["air_temperature"].asString() + "°C\n";
            weatherInfo += data["cloud_area_fraction"].asString() + "% clouds";
        }
    } else {
        weatherInfo = "Error parsing weather data";
    }

    return weatherInfo;
}

void displayWeather(DFRobot_RGBLCD1602& lcd, const std::string& weatherMessage) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.printf(weatherMessage.c_str());
}

void updateWeather(DFRobot_RGBLCD1602& lcd, float latitude, float longitude) {
    while (true) {
        std::string weather = getWeather(latitude, longitude);
        displayWeather(lcd, weather);
        ThisThread::sleep_for(std::chrono::minutes(15)); // Refresh every 15 minutes
    }
}