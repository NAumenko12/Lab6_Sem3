#pragma once
#include <string>
#include <pqxx/pqxx>
#include "vector.h"

using namespace std;

class TablePrinter{
private:
    static size_t CountSymbols(const string& text);
    static string ReadCell(const pqxx::result& rows, int row, int column);
    static void PrintCell(const string& text, size_t width);
    Vector<size_t> MeasureColumns(const pqxx::result& rows) const;

public:
    void Print(const pqxx::result& rows) const;
};
