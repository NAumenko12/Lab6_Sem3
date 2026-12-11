#pragma once
#include <string>
#include "vector.h"

using namespace std;

class EnvFile{
private:
    Vector<string> keys;
    Vector<string> values;

public:
    explicit EnvFile(const string& path);
    string Get(const string& key) const;
};
