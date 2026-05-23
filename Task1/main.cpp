#include "warehouse.h"
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

int main() {
    initWarehouse();

    string line;
    cout << "Введите команды (ADD/REMOVE/INFO, для выхода CTRL+Z или пустая строка):\n";
    while (getline(cin, line)) {
        if (line.empty()) break;
        istringstream iss(line);
        string cmd;
        iss >> cmd;
        if (cmd == "ADD") {
            string product, address;
            int amount;
            iss >> product >> amount >> address;
            if (!iss.fail()) addProduct(product, amount, address);
            else cout << "Неверный формат. Пример: ADD Яблоки 5 A0101\n";
        } else if (cmd == "REMOVE") {
            string product, address;
            int amount;
            iss >> product >> amount >> address;
            if (!iss.fail()) removeProduct(product, amount, address);
            else cout << "Неверный формат. Пример: REMOVE Яблоки 3 A0101\n";
        } else if (cmd == "INFO") {
            printInfo();
        } else {
            cout << "Неизвестная команда. Доступны: ADD, REMOVE, INFO\n";
        }
    }
    return 0;
}