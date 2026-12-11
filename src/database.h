#pragma once
#include <string>
#include <pqxx/pqxx>
#include "env_file.h"
#include "vector.h"

using namespace std;

class Database{
private:
    pqxx::connection connection;

    static string MakeConnectionString(const EnvFile& env);

public:
    explicit Database(const EnvFile& env);
    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;
    pqxx::result Execute(const string& query, const Vector<string>& parameters);
};
