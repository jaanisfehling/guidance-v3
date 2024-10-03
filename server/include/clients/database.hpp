#ifndef DATABASE_HPP
#define DATABASE_HPP

#include "imu_state.hpp"
#include <cstdint>
#include <sqlite3.h>

class Database {
  private:
    sqlite3 *db;
    char *err_msg = 0;
    uint32_t last_id = 0;

  public:
    Database();

    void write_imu_state(IMUState &state);
    IMUState read_last();
    std::vector<IMUState> read_all();
    void delete_all(IMUState &new_start);
};

#endif