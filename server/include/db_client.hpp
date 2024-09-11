#ifndef DB_CLIENT_HPP
#define DB_CLIENT_HPP

#include "imu_state.hpp"
#include <cstdint>
#include <sqlite3.h>

class DBClient {
  private:
    sqlite3 *db;
    char *err_msg = 0;
    uint32_t last_id = 0;
    uint32_t start_id = 0;

  public:
    DBClient();

    void write_imu_state(IMUState &state);
    IMUState read_last();
    std::vector<IMUState> read_all();
    void delete_all(IMUState &new_start);
};

#endif