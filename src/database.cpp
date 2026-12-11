#include "database.h"

Database::Database(const EnvFile& env) : connection(MakeConnectionString(env)) {}

string Database::MakeConnectionString(const EnvFile& env){
    string text = "host=" + env.Get("DB_HOST");
    text += " port=" + env.Get("DB_PORT");
    text += " dbname=" + env.Get("DB_NAME");
    text += " user=" + env.Get("DB_USER");
    string password = env.Get("DB_PASSWORD");
    if (!password.empty()){
        text += " password=" + password;
    }
    return text;
}

pqxx::result Database::Execute(const string& query, const Vector<string>& parameters){
    pqxx::params values;
    for (size_t index = 0; index < parameters.Size(); index++){
        values.append(parameters[index]);
    }
    pqxx::work transaction(connection);
    pqxx::result rows = transaction.exec(query, values);
    transaction.commit();
    return rows;
}
