#include "state.hpp"
#include <boost/json.hpp>
#include <boost/json/src.hpp>

class State {
    public:
        double lat;
        double lon;
        float alt;
        float heading;
        float roll;
        float pitch;
        float speed;

        void Init(double lat, double lon, float alt, float heading, float roll, float pitch, float speed) {
            this->lat = lat;
            this->lon = lon;
            this->alt = alt;
            this->heading = heading;
            this->roll = roll;
            this->pitch = pitch;
            this->speed = speed;
        }
        
        std::string toJSON() 
        {
            boost::json::object json;
            json["lat"] = lat;
            json["lon"] = lon;
            json["alt"] = alt;
            json["heading"] = heading;
            json["roll"] = roll;
            json["pitch"] = pitch;
            json["speed"] = speed;

            std::string jsonStr = boost::json::serialize(json);
            return jsonStr;
        }
};