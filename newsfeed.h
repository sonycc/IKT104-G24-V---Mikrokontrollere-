#ifndef NEWSFEED_H
#define NEWSFEED_H

#include "mbed.h"
#include "json.hpp"

using json = nlohmann::json;

json getNewsFeed(NetworkInterface *network);


#endif // NEWSFEED_H
