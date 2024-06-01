#ifndef DB_CLIENT_HPP
#define DB_CLIENT_HPP

#include <mongocxx/client.hpp>
#include <mongocxx/instance.hpp>
#include "imu_state.hpp"

class DBClient {
    private:
        mongocxx::database imu_db;
        mongocxx::collection imu_collection;

    public:
        DBClient();
        void insert_imu_state(IMUState state);
};

#endif