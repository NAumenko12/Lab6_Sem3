#include <iostream>
#include "env_file.h"
#include "database.h"
#include "menu.h"

using namespace std;

int main(){
    try {
        EnvFile env(".env");
        Database database(env);
        Menu menu(database, "sql/queries/");
        menu.Run();
    } catch (const exception& error){
        cerr << "Ошибка: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
