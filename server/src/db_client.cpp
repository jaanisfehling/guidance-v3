#include "db_client.hpp"
#include "utils.hpp"
// #include <bsoncxx/json.hpp>
// #include <mongocxx/uri.hpp>
// #include <bsoncxx/builder/basic/kvp.hpp>
// #include <bsoncxx/builder/basic/document.hpp>
#include <algorithm>
#include <iostream>
#include <vector>

// using bsoncxx::builder::basic::kvp;
// using bsoncxx::builder::basic::make_array;
// using bsoncxx::builder::basic::make_document;

DBClient::DBClient() {
    // std::string mongo_uri_str = getenv_default("MONGODB_URI",
    // "mongodb://127.0.0.1:27017/");
    //   const mongocxx::uri mongo_uri = mongocxx::uri{ mongo_uri_str };
    // const std::string db_name = "imu-db";

    // std::cout << "Connecting to Database at " + mongo_uri_str << std::endl;
    //   mongocxx::options::client client_options;
    //   auto api = mongocxx::options::server_api{
    //   mongocxx::options::server_api::version::k_version_1 };
    //   client_options.server_api_opts(api);
    //   mongocxx::client conn{mongo_uri, client_options};

    // auto dbs = conn.list_database_names();
    //// Check if database does not exist
    // if (!(std::find(dbs.begin(), dbs.end(), db_name) != dbs.end()))
    //{
    //	// Create a new database
    //       conn[db_name];
    //}
    // imu_db = conn.database(db_name);

    // std::string collection_name = getenv_default("DB_COLLECTION_NAME",
    // "imu-collection-" + std::format("{:%FT%TZ}",
    // std::chrono::system_clock::now()));
    // imu_db.create_collection(collection_name);
    // imu_collection = imu_db.collection(collection_name);
}

void DBClient::write_imu_state(IMUState &state) {
    history.push_back(state);

    // last_id++;
    // imu_collection.insert_one(make_document(
    //							kvp("lat", state.lat),
    //						 	kvp("lon", state.lon),
    //						 	kvp("alt", state.alt),
    //						 	kvp("heading",
    // state.heading),
    // kvp("roll", state.roll),
    // kvp("pitch", state.pitch),
    // kvp("speed", state.speed), kvp("distance", state.distance),
    // kvp("distance_remaining", state.distance_remaining),
    // kvp("h_dev", state.h_dev)));
}

IMUState DBClient::read_last() {
    return history.back();

    // auto doc = imu_collection.find_one({});
    // IMUState state;
    // state.lat = doc["lat"].get_double();
    // state.lon = doc["lon"].get_double();
    // state.alt = doc["alt"].get_double();
    // state.heading = doc["heading"].get_double();
    // state.roll = doc["roll"].get_double();
    // state.pitch = doc["pitch"].get_double();
    // state.speed = doc["speed"].get_double();
    // state.distance = doc["distance"].get_double();
    // state.distance_remaining = doc["distance_remaining"].get_double();
    // state.h_dev = doc["h_dev"].get_double();
    // return state;
}

std::vector<IMUState> DBClient::read_all() {
    return history;

    // std::vector<IMUState> states;
    // auto cursor = imu_collection.find({});
    // for (auto&& doc : cursor) {
    //	IMUState state;
    //	state.lat = doc["lat"].get_double();
    //	state.lon = doc["lon"].get_double();
    //	state.alt = doc["alt"].get_double();
    //	state.heading = doc["heading"].get_double();
    //	state.roll = doc["roll"].get_double();
    //	state.pitch = doc["pitch"].get_double();
    //	state.speed = doc["speed"].get_double();
    //	state.distance = doc["distance"].get_double();
    //	state.distance_remaining = doc["distance_remaining"].get_double();
    //	state.h_dev = doc["h_dev"].get_double();
    //	states.push_back(state);
    // }
    // return states;
}

// Delete all entries in the database, and insert the new start state
void DBClient::delete_all(IMUState &new_start) {
    history.clear();
    history.push_back(new_start);
}