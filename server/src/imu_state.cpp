#include "imu_state.hpp"
#include <boost/json.hpp>
#include <boost/json/src.hpp>

std::string IMUState::toJSON() 
{
    boost::json::object json;
    json["lat"] = lat;
    json["lon"] = lon;
    json["alt"] = alt;
    json["heading"] = heading;
    json["roll"] = roll;
    json["pitch"] = pitch;
    json["speed"] = speed;
    json["distance"] = distance;
    json["distance_remaining"] = distance_remaining;

    std::string jsonStr = boost::json::serialize(json);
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