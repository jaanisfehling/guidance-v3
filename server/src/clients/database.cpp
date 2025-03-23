#include "clients/database.hpp"
#include "log.hpp"
#include <boost/date_time/posix_time/posix_time.hpp>
#include <utils.hpp>

using namespace boost::posix_time;

int log_result(__attribute__((unused)) void *not_used, int argc, char **argv,
               char **az_col_name) {
    for (int i = 0; i < argc; i++) {
        LOG(info) << "SQLite: " << az_col_name[i] << ": "
                  << (argv[i] ? argv[i] : "NULL");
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
        LOG(error) << "Can't open database";
    }

    // Activate WAL mode
    const char *query = "PRAGMA journal_mode=WAL;";
    rc = sqlite3_exec(db, query, log_result, 0, &err_msg);
    if (rc != SQLITE_OK) {
        LOG(error) << "SQL error activating WAL mode: " << err_msg;
        sqlite3_free(err_msg);
    }

    // Create state table
    query = "CREATE TABLE IF NOT EXISTS state ("
            "id INTEGER PRIMARY KEY, "
            "timestamp TEXT NOT NULL DEFAULT (strftime('%Y-%m-%d %H:%M:%f000', "
            "'now')), "
            "data TEXT);";
    rc = sqlite3_exec(db, query, log_result, 0, &err_msg);
    if (rc != SQLITE_OK) {
        LOG(error) << "SQL error creating state table: " << err_msg;
        sqlite3_free(err_msg);
    }

    // Create start state table
    query = "CREATE TABLE IF NOT EXISTS start ("
            "timestamp TEXT NOT NULL DEFAULT (strftime('%Y-%m-%d %H:%M:%f000', "
            "'now')), "
            "data TEXT);";
    rc = sqlite3_exec(db, query, log_result, 0, &err_msg);
    if (rc != SQLITE_OK) {
        LOG(error) << "SQL error creating start table: " << err_msg;
        sqlite3_free(err_msg);
    }

    // Create target state table
    query = "CREATE TABLE IF NOT EXISTS target ("
            "timestamp TEXT NOT NULL DEFAULT (strftime('%Y-%m-%d %H:%M:%f000', "
            "'now')), "
            "data TEXT);";
    rc = sqlite3_exec(db, query, log_result, 0, &err_msg);
    if (rc != SQLITE_OK) {
        LOG(error) << "SQL error creating start table: " << err_msg;
        sqlite3_free(err_msg);
    }
}

Database::~Database() { sqlite3_close(db); }

IMUState Database::read_last() {
    const char *query = "SELECT data FROM state WHERE id = (SELECT MAX(id) "
                        "FROM state);";
    return read_state(query);
}

IMUState Database::read_start() {
    const char *query =
        "SELECT data FROM start ORDER BY timestamp DESC LIMIT 1;";
    return read_state(query);
}

IMUState Database::read_target() {
    const char *query =
        "SELECT data FROM target ORDER BY timestamp DESC LIMIT 1;";
    return read_state(query);
}

IMUState Database::read_state(const char *query) {
    IMUState state;
    auto callback = [](void *state_ptr, int argc, char **argv,
                       __attribute__((unused)) char **az_col_name) {
        if (argc == 1 && argv[0]) {
            IMUState *state = static_cast<IMUState *>(state_ptr);
            *state = value_to<IMUState>(parse(argv[0]));
        }
        return 0;
    };
    int rc = sqlite3_exec(db, query, callback, &state, &err_msg);
    if (rc != SQLITE_OK) {
        LOG(error) << "SQL error reading state: " << err_msg;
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
        LOG(error) << "SQL error reading all states: " << err_msg;
        sqlite3_free(err_msg);
    }
    return states;
}

void Database::write_imu_state(const IMUState &state) {
    std::string json_str = serialize(value_from(state));
    std::string query = "INSERT INTO state (data) VALUES ('" + json_str + "');";
    write_state(query);
}

void Database::write_start(const IMUState &state) {
    std::string json_str = serialize(value_from(state));
    std::string query = "INSERT INTO start (data) VALUES ('" + json_str + "');";
    write_state(query);
}

void Database::write_target(const IMUState &state) {
    std::string json_str = serialize(value_from(state));
    std::string query =
        "INSERT INTO target (data) VALUES ('" + json_str + "');";
    write_state(query);
}

void Database::write_state(const std::string &query) {
    int rc = sqlite3_exec(db, query.c_str(), log_result, 0, &err_msg);
    if (rc != SQLITE_OK) {
        LOG(error) << "SQL error writing IMU State: " << err_msg;
        sqlite3_free(err_msg);
    }
}

void Database::delete_all() {
    const char *query = "DELETE FROM state;";
    int rc = sqlite3_exec(db, query, log_result, 0, &err_msg);
    if (rc != SQLITE_OK) {
        LOG(error) << "SQL error deleting all states: " << err_msg;
        sqlite3_free(err_msg);
    }

    query = "DELETE FROM start;";
    rc = sqlite3_exec(db, query, log_result, 0, &err_msg);
    if (rc != SQLITE_OK) {
        LOG(error) << "SQL error deleting start state: " << err_msg;
        sqlite3_free(err_msg);
    }

    query = "DELETE FROM target;";
    rc = sqlite3_exec(db, query, log_result, 0, &err_msg);
    if (rc != SQLITE_OK) {
        LOG(error) << "SQL error deleting target state: " << err_msg;
        sqlite3_free(err_msg);
    }
}
