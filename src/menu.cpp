#include "menu.h"
#include <iostream>
#include <stdexcept>

Menu::Menu(Database& database, const string& directory) : database(database), directory(directory) {
    Add(Query("Пациенты на лечении и их врачи", "01_current_patients.sql"));
    Query schedule("Расписание процедур пациента", "02_patient_schedule.sql");
    schedule.AddPrompt("Часть ФИО пациента");
    Add(schedule);
    Add(Query("Стоимость лечения каждого пациента", "03_treatment_cost.sql"));
    Add(Query("Нагрузка врачей", "04_doctor_load.sql"));
    Query popular("Процедуры, проведённые больше N раз", "05_popular_procedures.sql");
    popular.AddPrompt("N");
    Add(popular);
    Add(Query("Процедуры, которые ни разу не назначали", "06_unused_procedures.sql"));
    Add(Query("Пациенты с лечением дороже среднего", "07_above_average.sql"));
    Query patient("Добавить пациента", "08_add_patient.sql");
    patient.AddPrompt("ФИО");
    patient.AddPrompt("Дата рождения (ГГГГ-ММ-ДД)");
    patient.AddPrompt("Телефон");
    Add(patient);
    Query done("Отметить сеанс проведённым", "09_mark_session_done.sql");
    done.AddPrompt("Номер сеанса");
    Add(done);
    Query removal("Удалить запланированный сеанс", "10_delete_session.sql");
    removal.AddPrompt("Номер сеанса");
    Add(removal);
    Add(Query("Таблица: пациенты", "11_table_patients.sql"));
    Add(Query("Таблица: врачи", "12_table_doctors.sql"));
    Add(Query("Таблица: процедуры", "13_table_procedures.sql"));
    Add(Query("Таблица: курсы лечения", "14_table_courses.sql"));
    Add(Query("Таблица: сеансы", "15_table_sessions.sql"));
}

void Menu::Add(const Query& query){
    queries.PushBack(query);
}

void Menu::PrintOptions() const{
    cout << "\n=== Реабилитационный центр ===\n";
    for (size_t index = 0; index < queries.Size(); index++){
        cout << index + 1 << ". " << queries[index].GetTitle() << "\n";
    }
    cout << "0. Выход\n";
    cout << "Выбор: ";
}

bool Menu::IsNumber(const string& text) const{
    if (text.empty()){
        return false;
    }
    for (char symbol : text){
        if (symbol < '0' || symbol > '9'){
            return false;
        }
    }
    return true;
}

void Menu::Choose(const string& answer){
    if (!IsNumber(answer) || answer.size() > 2){
        cout << "Введите номер пункта меню\n";
        return;
    }
    size_t number = stoul(answer);
    if (number < 1 || number > queries.Size()){
        cout << "Нет такого пункта меню\n";
        return;
    }
    try {
        queries[number - 1].Run(database, directory);
    } catch (const pqxx::sql_error& error){
        cout << "Ошибка запроса: " << error.what() << "\n";
    }
}

void Menu::Run(){
    while (true){
        PrintOptions();
        string answer;
        if (!getline(cin, answer)){
            break;
        }
        if (answer == "0"){
            break;
        }
        Choose(answer);
    }
}
