#include "sql_file.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

SqlFile::SqlFile(const string& path) : path(path) {}

string SqlFile::Read() const{
    ifstream file(path);
    if (!file.is_open()){
        throw runtime_error("Не удалось открыть файл запроса " + path);
    }
    stringstream text;
    text << file.rdbuf();
    string query = text.str();
    if (query.empty()){
        throw runtime_error("Файл запроса " + path + " пустой");
    }
    return query;
}
