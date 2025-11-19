#include "Station.h"

Station::Station() : id(0), name(""), latitude(0.0), longitude(0.0) {}

Station::Station(int stationId, const std::string& stationName, double lat, double lon)
    : id(stationId), name(stationName), latitude(lat), longitude(lon) {}

int Station::getId() const {
    return id;
}

std::string Station::getName() const {
    return name;
}

double Station::getLatitude() const {
    return latitude;
}

double Station::getLongitude() const {
    return longitude;
}

void Station::setId(int stationId) {
    id = stationId;
}

void Station::setName(const std::string& stationName) {
    name = stationName;
}

void Station::setLatitude(double lat) {
    latitude = lat;
}

void Station::setLongitude(double lon) {
    longitude = lon;
}
