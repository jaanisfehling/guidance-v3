#include "db_client.hpp"
#include <bsoncxx/json.hpp>
#include <mongocxx/uri.hpp>
#include <bsoncxx/builder/basic/kvp.hpp>
#include <bsoncxx/builder/basic/document.hpp>
#include <algorithm>
#include <iostream>
#include <vector>

using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::make_array;
using bsoncxx::builder::basic::make_document;

DBClient::DBClient()
{
    char* mongo_uri_str = getenv("MONGODB_URI");
    if (mongo_uri_str == NULL) {
        std::cerr << "MONGODB_URI environment variable not set." << std::endl;
        exit(1);
    }
    else {
        std::string str(mongo_uri_str);
    }
    static const mongocxx::uri mongo_uri = mongocxx::uri{ mongo_uri_str };
	const std::string db_name = "imu-db";
	const std::string collection_name = "imu-collection";

    mongocxx::instance inst{};
    mongocxx::options::client client_options;
    auto api = mongocxx::options::server_api{ mongocxx::options::server_api::version::k_version_1 };
    client_options.server_api_opts(api);
    mongocxx::client conn{mongo_uri, client_options};

	auto dbs = conn.list_database_names();
	// Check if database already exists.
	if (!(std::find(dbs.begin(), dbs.end(), db_name) != dbs.end()))
	{
		// Create a new database
        conn[db_name];
	}
	imu_db = conn.database(db_name);

	auto all_collections = imu_db.list_collection_names();
    // Check if collection already exists.
	if (!(std::find(all_collections.begin(), all_collections.end(), collection_name) != all_collections.end()))
	{
		imu_db.create_collection(collection_name);
	}
	imu_collection = imu_db.collection(collection_name);
}

void DBClient::write_imu_state(IMUState state)
{
	last_id++;
	imu_collection.insert_one(make_document(
								kvp("lat", state.lat),
							 	kvp("lon", state.lon),
							 	kvp("alt", state.alt),
							 	kvp("heading", state.heading),
							 	kvp("roll", state.roll),
							 	kvp("pitch", state.pitch),
							 	kvp("speed", state.speed),
							 	kvp("distance", state.distance),
							 	kvp("distance_remaining", state.distance_remaining),
							 	kvp("h_dev", state.h_dev)));
}

std::vector<IMUState> DBClient::read_all()
{
	std::vector<IMUState> states;
	auto cursor = imu_collection.find({});
	for (auto&& doc : cursor) {
		IMUState state;
		state.lat = doc["lat"].get_double();
		state.lon = doc["lon"].get_double();
		state.alt = doc["alt"].get_double();
		state.heading = doc["heading"].get_double();
		state.roll = doc["roll"].get_double();
		state.pitch = doc["pitch"].get_double();
		state.speed = doc["speed"].get_double();
		state.distance = doc["distance"].get_double();
		state.distance_remaining = doc["distance_remaining"].get_double();
		state.h_dev = doc["h_dev"].get_double();
		states.push_back(state);
	}
	return states;
}