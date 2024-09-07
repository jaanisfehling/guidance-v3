#include "db_client.hpp"
#include <format>
#include <iostream>
#include <utils.hpp>

DBClient::DBClient() {
    // Connect to DB
    std::string db_name = getenv_default(
        "DB_NAME",
        "navigation_" +
            std::format("{:%FT%TZ}", std::chrono::system_clock::now()));
    int rc = sqlite3_open(db_name.c_str(), &db);

    // Create table
    const char *createTableSQL =
        "CREATE TABLE IF NOT EXISTS state (id INTEGER, data TEXT);";
    rc = sqlite3_exec(db, createTableSQL, log_result, 0, &err_msg);
    if (rc != SQLITE_OK) {
        std::cerr << "SQL error: " << err_msg << std::endl;
        sqlite3_free(err_msg);
    } else {
        std::cout << "Table created successfully" << std::endl;
    }

    // Read last id
    const char *selectDataSQL = "SELECT MAX(id) FROM state;";
    int last_id = 0;
    auto callback = [](void *data, int argc, char **argv, char **azColName) {
        if (argc > 0 && argv[0]) {
            int *last_id_ptr = static_cast<int *>(data);
            *last_id_ptr = std::stoi(argv[0]);
        }
        return 0;
    };
    rc = sqlite3_exec(db, selectDataSQL, callback, &last_id, &err_msg);
    if (rc != SQLITE_OK) {
        std::cerr << "SQL error: " << err_msg << std::endl;
        sqlite3_free(err_msg);
    }
}

void DBClient::write_imu_state(IMUState &state) {
    last_id++;
    std::string json_str = serialize(value_from(state));

    const char *insertDataSQL =
        ("INSERT INTO state (id, data) VALUES (" + std::to_string(last_id) +
         ", " + json_str + ");")
            .c_str();
    int rc = sqlite3_exec(db, insertDataSQL, log_result, 0, &err_msg);
    if (rc != SQLITE_OK) {
        std::cerr << "SQL error: " << err_msg << std::endl;
        sqlite3_free(err_msg);
    } else {
        std::cout << "Data inserted successfully" << std::endl;
    }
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

int log_result(void *data, int argc, char **argv, char **az_col_name) {
    for (int i = 0; i < argc; i++) {
        std::cout << az_col_name[i] << ": " << (argv[i] ? argv[i] : "NULL")
                  << std::endl;
    }
    std::cout << std::endl;
    return 0;
}