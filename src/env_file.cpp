#include "env_file.h"
#include <fstream>
#include <stdexcept>
#include <cstdlib>

EnvFile::EnvFile(const string& path){
    ifstream file(path);
    if (!file.is_open()){
        return;
    }
    string line;
    while (getline(file, line)){
        size_t separator = line.find('=');
        if (separator == string::npos){
            continue;
        }
        keys.PushBack(line.substr(0, separator));
        values.PushBack(line.substr(separator + 1));
    }
}

string EnvFile::Get(const string& key) const{
    const char* systemValue = getenv(key.c_str());
    if (systemValue != nullptr){
        return systemValue;
    }
    for (size_t index = 0; index < keys.Size(); index++){
        if (keys[index] == key){
            return values[index];
        }
    }
    throw runtime_error("Параметр " + key + " не задан ни в окружении, ни в .env");
}
