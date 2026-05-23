#include "queue.h"
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

int main() {
    cout << "Введите количество окон:\n>>> ";
    int windows;
    cin >> windows;
    cin.ignore(); // очистка после cin
    setWindowsCount(windows);

    string line;
    cout << "Вводите команды ENQUEUE <длительность> или DISTRIBUTE:\n";
    while (getline(cin, line)) {
        if (line.empty()) continue;
        istringstream iss(line);
        string cmd;
        iss >> cmd;
        if (cmd == "ENQUEUE") {
            int duration;
            iss >> duration;
            if (!iss.fail()) {
                enqueue(duration);
            } else {
                cout << "Неверный формат. Пример: ENQUEUE 10\n";
            }
        } else if (cmd == "DISTRIBUTE") {
            distribute();
            break; // завершаем после распределения
        } else if (cmd == "EXIT") {
            break;
        } else {
            cout << "Неизвестная команда. Доступны: ENQUEUE, DISTRIBUTE, EXIT\n";
        }
    }
    return 0;
}