#pragma once
#include <string>

using namespace std;

class SqlFile{
private:
    string path;

public:
    explicit SqlFile(const string& path);
    string Read() const;
};
