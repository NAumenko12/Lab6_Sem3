#include "query.h"
#include <iostream>
#include "sql_file.h"
#include "table_printer.h"

Query::Query(const string& title, const string& fileName) : title(title), fileName(fileName) {}

void Query::AddPrompt(const string& prompt){
    prompts.PushBack(prompt);
}

const string& Query::GetTitle() const{
    return title;
}

Vector<string> Query::AskParameters() const{
    Vector<string> answers;
    for (size_t index = 0; index < prompts.Size(); index++){
        cout << prompts[index] << ": ";
        string answer;
        getline(cin, answer);
        answers.PushBack(answer);
    }
    return answers;
}

void Query::Run(Database& database, const string& directory) const{
    SqlFile file(directory + fileName);
    string text = file.Read();
    Vector<string> parameters = AskParameters();
    pqxx::result rows = database.Execute(text, parameters);
    TablePrinter printer;
    printer.Print(rows);
}
