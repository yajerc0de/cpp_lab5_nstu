#include "tram.h"
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <algorithm>

using namespace std;

// Хранилище: трамвай -> список остановок
static map<string, vector<string>> trams;
// Индекс: остановка -> множество трамваев
static map<string, set<string>> stopToTrams;

Type getCommandType(const string& cmd) {
    if (cmd == "CREATE_TRAM") return Type::CREATE_TRAM;
    if (cmd == "TRAMS_IN_STOP") return Type::TRAMS_IN_STOP;
    if (cmd == "STOPS_IN_TRAM") return Type::STOPS_IN_TRAM;
    if (cmd == "TRAMS") return Type::TRAMS;
    return Type::UNKNOWN;
}

void createTram(const string& name, const vector<string>& stops) {
    // Проверка: трамвай уже существует?
    if (trams.find(name) != trams.end()) {
        cout << "Ошибка: Трамвай с именем " << name << " уже создан\n";
        return;
    }
    // Проверка: количество остановок >= 2
    if (stops.size() < 2) {
        cout << "Ошибка: Трамвай не может быть создан с одной остановкой\n";
        return;
    }
    // Проверка: нет дубликатов остановок
    set<string> uniqueStops(stops.begin(), stops.end());
    if (uniqueStops.size() != stops.size()) {
        cout << "Ошибка: Трамвай не может быть создан с двумя одинаковыми остановками\n";
        return;
    }

    // Сохраняем трамвай
    trams[name] = stops;
    // Обновляем индекс по остановкам
    for (const auto& stop : stops) {
        stopToTrams[stop].insert(name);
    }
    cout << "Трамвай " << name << " создан\n";
}

void tramsInStop(const string& stop) {
    auto it = stopToTrams.find(stop);
    if (it == stopToTrams.end() || it->second.empty()) {
        cout << "Ошибка: Остановка " << stop << " не найдена\n";
        return;
    }
    cout << "Трамваи на остановке " << stop << ": ";
    bool first = true;
    for (const auto& tram : it->second) {
        if (!first) cout << ", ";
        cout << tram;
        first = false;
    }
    cout << endl;
}

void stopsInTram(const string& name) {
    auto it = trams.find(name);
    if (it == trams.end()) {
        cout << "Ошибка: Трамвай " << name << " не найден\n";
        return;
    }
    const auto& stops = it->second;
    cout << "Остановки трамвая " << name << ": ";
    for (size_t i = 0; i < stops.size(); ++i) {
        if (i > 0) cout << " ";
        cout << stops[i];
    }
    cout << endl;

    // Для каждой остановки выводим другие трамваи
    for (const auto& stop : stops) {
        cout << "Остановка " << stop << ": ";
        const auto& tramsOnStop = stopToTrams[stop];
        // Копируем и удаляем текущий трамвай
        set<string> others = tramsOnStop;
        others.erase(name);
        if (others.empty()) {
            cout << "-";
        } else {
            bool first = true;
            for (const auto& tr : others) {
                if (!first) cout << ", ";
                cout << tr;
                first = false;
            }
        }
        cout << endl;
    }
}

void listAllTrams() {
    if (trams.empty()) {
        cout << "Ошибка: Трамваи не найдены\n";
        return;
    }
    for (const auto& pair : trams) {
        cout << "Трамвай " << pair.first << ": ";
        const auto& stops = pair.second;
        for (size_t i = 0; i < stops.size(); ++i) {
            if (i > 0) cout << " ";
            cout << stops[i];
        }
        cout << endl;
    }
}