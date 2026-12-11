#pragma once
#include <string>
#include "vector.h"
#include "database.h"

using namespace std;

class Query{
private:
    string title;
    string fileName;
    Vector<string> prompts;

    Vector<string> AskParameters() const;

public:
    Query() = default;
    Query(const string& title, const string& fileName);
    void AddPrompt(const string& prompt);
    const string& GetTitle() const;
    void Run(Database& database, const string& directory) const;
};
