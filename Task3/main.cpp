#include "tram.h"
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string line;
    cout << "Введите команды (CREATE_TRAM, TRAMS_IN_STOP, STOPS_IN_TRAM, TRAMS, EXIT):\n";
    while (getline(cin, line)) {
        if (line.empty()) continue;
        istringstream iss(line);
        string cmdStr;
        iss >> cmdStr;
        Type type = getCommandType(cmdStr);
        if (type == Type::UNKNOWN) {
            if (cmdStr == "EXIT") break;
            cout << "Неизвестная команда\n";
            continue;
        }

        switch (type) {
            case Type::CREATE_TRAM: {
                string name;
                int n;
                iss >> name >> n;
                if (iss.fail() || n < 2) {
                    cout << "Ошибка: формат CREATE_TRAM имя N остановка1 ... остановкаN\n";
                    break;
                }
                vector<string> stops;
                string stop;
                for (int i = 0; i < n; ++i) {
                    if (!(iss >> stop)) {
                        cout << "Ошибка: недостаточно остановок\n";
                        stops.clear();
                        break;
                    }
                    stops.push_back(stop);
                }
                if (!stops.empty()) {
                    createTram(name, stops);
                }
                break;
            }
            case Type::TRAMS_IN_STOP: {
                string stop;
                iss >> stop;
                if (iss.fail()) {
                    cout << "Ошибка: укажите остановку\n";
                } else {
                    tramsInStop(stop);
                }
                break;
            }
            case Type::STOPS_IN_TRAM: {
                string name;
                iss >> name;
                if (iss.fail()) {
                    cout << "Ошибка: укажите имя трамвая\n";
                } else {
                    stopsInTram(name);
                }
                break;
            }
            case Type::TRAMS:
                listAllTrams();
                break;
            default:
                break;
        }
    }
    return 0;
}