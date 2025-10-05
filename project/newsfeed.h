#ifndef NEWSFEED_H
#define NEWSFEED_H

#include "mbed.h"
#include "DFRobot_RGBLCD1602.h"

// Function to fetch the RSS feed
void fetchRSS(NetworkInterface *network, DFRobot_RGBLCD1602& lcd);

#endif // NEWSFEED_H
