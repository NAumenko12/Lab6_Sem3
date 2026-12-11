#pragma once
#include <string>
#include "vector.h"
#include "database.h"
#include "query.h"

using namespace std;

class Menu{
private:
    Database& database;
    string directory;
    Vector<Query> queries;

    void Add(const Query& query);
    void PrintOptions() const;
    bool IsNumber(const string& text) const;
    void Choose(const string& answer);

public:
    Menu(Database& database, const string& directory);
    void Run();
};
