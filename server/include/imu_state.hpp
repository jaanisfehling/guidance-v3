#ifndef IMU_STATE_HPP
#define IMU_STATE_HPP

#include <string>
#include <boost/json.hpp>

using namespace boost::json;

class IMUState {
    public:
        double lat;
        double lon;
        float alt;
        float heading;
        float roll;
        float pitch;
        float speed;
        double distance;
        double distance_remaining;
        double h_dev;

        IMUState(double lat, double lon, float alt, float heading, float roll, float pitch, float speed);
        // Constructor for target state
        IMUState(IMUState start, double distance, double azimuth, double depth);
        IMUState();

        bool is_null();
        void set_tunneled_distance(IMUState& start);
        void set_remaining_distance(IMUState& target);
        double calculate_target_tunnel_heading(IMUState& target);
        void set_horizontal_deviation(IMUState& start, double target_tunnel_heading);
        double to_360(double azi);
};

namespace boost { namespace json {

    template<typename value>
    void
    tag_invoke(const value_from_tag&, value& jv, IMUState const& state)
    {
        object json;
        json["lat"] = state.lat;
        json["lon"] = state.lon;
        json["alt"] = state.alt;
        json["heading"] = state.heading;
        json["roll"] = state.roll;
        json["pitch"] = state.pitch;
        json["speed"] = state.speed;
        json["distance"] = state.distance;
        json["distance_remaining"] = state.distance_remaining;
        json["h_dev"] = state.h_dev;
        jv = json;
    }

    template<typename value>
    IMUState
    tag_invoke(const value_to_tag<IMUState>&, value const& jv)
    {
        object const& obj = jv.as_object();
        IMUState state = IMUState(obj.at("lat").as_double(), obj.at("lon").as_double(), obj.at("alt").as_double(), obj.at("heading").as_double(), obj.at("roll").as_double(), obj.at("pitch").as_double(), obj.at("speed").as_double());
        state.distance = obj.at("distance").as_double();
        state.distance_remaining = obj.at("distance_remaining").as_double();
        state.h_dev = obj.at("h_dev").as_double();
        return state;
    }

}}

#endif