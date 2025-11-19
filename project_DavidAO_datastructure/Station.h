#pragma once
#include <string>

class Station {
private:
    int id;
    std::string name;
    double latitude;
    double longitude;

public:
    Station();
    Station(int stationId, const std::string& stationName, double lat, double lon);
    
    int getId() const;
    std::string getName() const;
    double getLatitude() const;
    double getLongitude() const;
    
    void setId(int stationId);
    void setName(const std::string& stationName);
    void setLatitude(double lat);
    void setLongitude(double lon);
};
