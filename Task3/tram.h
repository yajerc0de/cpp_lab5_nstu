#ifndef TRAM_H
#define TRAM_H

#include <string>
#include <vector>

using namespace std;

// Типы команд
enum class Type {
    CREATE_TRAM,
    TRAMS_IN_STOP,
    STOPS_IN_TRAM,
    TRAMS,
    UNKNOWN
};

// Преобразование строки в тип команды
Type getCommandType(const string& cmd);

// Основные функции
void createTram(const string& name, const vector<string>& stops);
void tramsInStop(const string& stop);
void stopsInTram(const string& name);
void listAllTrams();

#endif