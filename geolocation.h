// geolocation.h
#ifndef GEOLOCATION_H
#define GEOLOCATION_H

#include "json.hpp"
#include "mbed.h"


nlohmann::json GetInitialInformation(NetworkInterface *network);

#endif
