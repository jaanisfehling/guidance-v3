#include "imu_state.hpp"
#include <boost/json.hpp>
#include <GeographicLib/Geodesic.hpp>

using namespace GeographicLib;
using namespace boost::json;

std::string IMUState::toJSON() 
{
     
    object json;
    json["lat"] = lat;
    json["lon"] = lon;
    json["alt"] = alt;
    json["heading"] = heading;
    json["roll"] = roll;
    json["pitch"] = pitch;
    json["speed"] = speed;
    json["distance"] = distance;
    json["distance_remaining"] = distance_remaining;

    std::string jsonStr = serialize(json);
    return jsonStr;
}

bool IMUState::isNull()
{
    return lat == 0.0
        && lon == 0.0
        && alt == 0.0
        && heading == 0.0
        && roll == 0.0
        && pitch == 0.0
        && speed == 0.0
        && distance == 0.0
        && distance_remaining == 0.0;
}

void IMUState::setTunneledDistance(IMUState start) {
    double azi1;
    double azi2;
    Geodesic::WGS84().Inverse(start.lat, start.lon, lat, lon, distance, azi1, azi2);
}

void IMUState::setRemainingDistance(IMUState target) {
    double azi1;
    double azi2;
    Geodesic::WGS84().Inverse(lat, lon, target.lat, target.lon, distance_remaining, azi1, azi2);
}