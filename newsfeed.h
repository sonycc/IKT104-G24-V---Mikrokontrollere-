#ifndef NEWSFEED_H
#define NEWSFEED_H

#include "mbed.h"
#include "json.hpp"
#include "DFRobot_RGBLCD1602.h"


using json = nlohmann::json;

json getNewsFeed(NetworkInterface *network);
void printTitles(const json &jsonData, DFRobot_RGBLCD1602& lcd);


#endif // NEWSFEED_H
