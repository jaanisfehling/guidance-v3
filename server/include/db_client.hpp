#ifndef DB_CLIENT_HPP
#define DB_CLIENT_HPP

//#include <mongocxx/client.hpp>
//#include <mongocxx/instance.hpp>
#include "imu_state.hpp"

class DBClient {
    private:
        //mongocxx::instance inst{};
        //mongocxx::database imu_db;
        //mongocxx::collection imu_collection;
        //uint last_id;
        std::vector<IMUState> history = std::vector<IMUState>();

    public:
        DBClient();
        void write_imu_state(IMUState& state);
        IMUState read_last();
        std::vector<IMUState> read_all();
        void delete_all(IMUState& new_start);
};

#endif