#include "clients/database.hpp"
#include <boost/date_time/posix_time/posix_time.hpp>
#include <format>
#include <iostream>
#include <utils.hpp>

using namespace boost::posix_time;

int log_result(__attribute__((unused)) void *not_used, int argc, char **argv,
               char **az_col_name) {
    for (int i = 0; i < argc; i++) {
        std::cout << "SQLite: " << az_col_name[i] << ": "
                  << (argv[i] ? argv[i] : "NULL") << std::endl;
    }
    return 0;
}

Database::Database() {
    // Connect to DB
    std::string db_path = getenv_default(
        "DB_PATH",
        "navigation_" +
            to_iso_extended_string(microsec_clock::universal_time()) +
            ".sqlite3");
    int rc = sqlite3_open(db_path.c_str(), &db);
    if (rc != SQLITE_OK) {
        std::cerr << "Can't open database" << std::endl;
    }

    // Activate WAL mode
    const char *query = "PRAGMA journal_mode=WAL;";
    rc = sqlite3_exec(db, query, log_result, 0, &err_msg);
    if (rc != SQLITE_OK) {
        std::cerr << "SQL error activating WAL mode: " << err_msg << std::endl;
        sqlite3_free(err_msg);
    }

    // Create table
    query = "CREATE TABLE IF NOT EXISTS state (id INTEGER, data TEXT);";
    rc = sqlite3_exec(db, query, log_result, 0, &err_msg);
    if (rc != SQLITE_OK) {
        std::cerr << "SQL error creating table: " << err_msg << std::endl;
        sqlite3_free(err_msg);
    }

    // Read last id
    query = "SELECT MAX(id) FROM state;";
    auto callback = [](void *last_id_ptr, int argc, char **argv,
                       __attribute__((unused)) char **az_col_name) {
        if (argc > 0 && argv[0]) {
            int *last_id = static_cast<int *>(last_id_ptr);
            *last_id = std::stoi(argv[0]);
        }
        return 0;
    };
    rc = sqlite3_exec(db, query, callback, &last_id, &err_msg);
    if (rc != SQLITE_OK) {
        std::cerr << "SQL error reading last_id: " << err_msg << std::endl;
        last_id = 0;
        sqlite3_free(err_msg);
    }
    std::cout << "Last state ID: " << last_id << std::endl;
}

void Database::write_imu_state(IMUState &state) {
    last_id++;
    std::string json_str = serialize(value_from(state));

    // first create std::string and later convert to char* to avoid string
    // getting destroyed before sqlite3_exec
    std::string query = "INSERT INTO state (id, data) VALUES (" +
                        std::to_string(last_id) + ", '" + json_str + "');";
    int rc = sqlite3_exec(db, query.c_str(), log_result, 0, &err_msg);
    if (rc != SQLITE_OK) {
        std::cerr << "SQL error writing IMU State: " << err_msg << std::endl;
        sqlite3_free(err_msg);
    }
}

IMUState Database::read_last() {
    IMUState state;
    const char *query = "SELECT data FROM state ORDER BY id DESC LIMIT 1;";
    auto callback = [](void *data, int argc, char **argv,
                       __attribute__((unused)) char **az_col_name) {
        if (argc == 1 && argv[0]) {
            IMUState *state_ptr = static_cast<IMUState *>(data);
            std::string json_str = argv[0];
            *state_ptr = value_to<IMUState>(parse(json_str));
        }
        return 0;
    };
    int rc = sqlite3_exec(db, query, callback, &state, &err_msg);
    if (rc != SQLITE_OK) {
        std::cerr << "SQL error reading last IMU State: " << err_msg
                  << std::endl;
        sqlite3_free(err_msg);
    }
    return state;
}

std::vector<IMUState> Database::read_all() {
    std::vector<IMUState> states;
    const char *query = "SELECT data FROM state;";
    auto callback = [](void *states_ptr, int argc, char **argv,
                       __attribute__((unused)) char **az_col_name) {
        if (argc == 1 && argv[0]) {
            std::vector<IMUState> *states =
                static_cast<std::vector<IMUState> *>(states_ptr);
            states->push_back(value_to<IMUState>(parse(argv[0])));
        }
        return 0;
    };
    int rc = sqlite3_exec(db, query, callback, &states, &err_msg);
    if (rc != SQLITE_OK) {
        std::cerr << "SQL error reading all states: " << err_msg << std::endl;
        sqlite3_free(err_msg);
    }
    return states;
}

void Database::delete_all(IMUState &new_start) {
    const char *query = "DELETE FROM state;";
    int rc = sqlite3_exec(db, query, log_result, 0, &err_msg);
    if (rc != SQLITE_OK) {
        std::cerr << "SQL error deleting all states: " << err_msg << std::endl;
        sqlite3_free(err_msg);
    }
    write_imu_state(new_start);
}
