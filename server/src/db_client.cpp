#include "db_client.hpp"
#include <bsoncxx/builder/stream/document.hpp>
#include <bsoncxx/json.hpp>
#include <mongocxx/uri.hpp>
#include <algorithm>
#include <iostream>
#include <vector>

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
		// Create a new database & collection for students.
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

// Insert a document into the given collection.
void DBClient::insert_imu_state(IMUState state)
{
	bsoncxx::builder::stream::document document{};
	document << "lat" << state.lat
			 << "lon" << state.lon
			 << "alt" << state.alt
			 << "heading" << state.heading
			 << "roll" << state.roll
			 << "pitch" << state.pitch
			 << "speed" << state.speed
			 << "distance" << state.distance
			 << "distance_remaining" << state.distance_remaining
			 << "h_dev" << state.h_dev
	         << bsoncxx::builder::stream::finalize;
	imu_collection.insert_one(document.view());
}
