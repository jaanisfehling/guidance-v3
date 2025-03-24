#ifndef DATABASE_HPP
#define DATABASE_HPP

#include "nav/imu_state.hpp"
#include <cstdint>
#include <sqlite3.h>

class Database {
  private:
    sqlite3 *db;
    char *err_msg = 0;

    IMUState read_state(const char *query);
    void write_state(const std::string &query);

  public:
    Database();
    ~Database();

    IMUState read_last();
    IMUState read_start();
    IMUState read_target();
    std::vector<IMUState> read_all();
    void write_imu_state(const IMUState &state);
    void write_start(const IMUState &state);
    void write_target(const IMUState &state);
    void delete_all();
};

#endif