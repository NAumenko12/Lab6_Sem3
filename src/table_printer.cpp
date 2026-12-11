#include "table_printer.h"
#include <iostream>

size_t TablePrinter::CountSymbols(const string& text){
    size_t symbols = 0;
    for (char byte : text){
        bool isContinuation = (byte & 0xC0) == 0x80;
        if (!isContinuation){
            symbols++;
        }
    }
    return symbols;
}

string TablePrinter::ReadCell(const pqxx::result& rows, int row, int column){
    pqxx::field_ref cell = rows[row][column];
    if (cell.is_null()){
        return "-";
    }
    return cell.c_str();
}

void TablePrinter::PrintCell(const string& text, size_t width){
    cout << " " << text;
    size_t symbols = CountSymbols(text);
    for (size_t space = symbols; space < width; space++){
        cout << " ";
    }
    cout << " |";
}

Vector<size_t> TablePrinter::MeasureColumns(const pqxx::result& rows) const{
    int columnCount = rows.columns();
    int rowCount = rows.size();
    Vector<size_t> widths(columnCount);
    for (int column = 0; column < columnCount; column++){
        widths[column] = CountSymbols(rows.column_name(column));
        for (int row = 0; row < rowCount; row++){
            size_t symbols = CountSymbols(ReadCell(rows, row, column));
            if (symbols > widths[column]){
                widths[column] = symbols;
            }
        }
    }
    return widths;
}

void TablePrinter::Print(const pqxx::result& rows) const{
    int columnCount = rows.columns();
    int rowCount = rows.size();
    if (columnCount == 0){
        cout << "Выполнено, затронуто строк: " << rows.affected_rows() << "\n";
        return;
    }
    if (rowCount == 0){
        cout << "Ничего не найдено\n";
        return;
    }
    Vector<size_t> widths = MeasureColumns(rows);
    cout << "|";
    for (int column = 0; column < columnCount; column++){
        PrintCell(rows.column_name(column), widths[column]);
    }
    cout << "\n|";
    for (int column = 0; column < columnCount; column++){
        cout << string(widths[column] + 2, '-') << "|";
    }
    cout << "\n";
    for (int row = 0; row < rowCount; row++){
        cout << "|";
        for (int column = 0; column < columnCount; column++){
            PrintCell(ReadCell(rows, row, column), widths[column]);
        }
        cout << "\n";
    }
    cout << "Строк: " << rowCount << "\n";
}
