#include "regions.h"
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

int main() {
    string line;
    cout << "Введите команды (CHANGE, RENAME, ABOUT, ALL):\n";
    while (getline(cin, line)) {
        if (line.empty()) continue;
        istringstream iss(line);
        string cmd;
        iss >> cmd;
        if (cmd == "CHANGE") {
            string region, center;
            iss >> region >> center;
            if (!iss.fail()) changeRegion(region, center);
            else cout << "Неверный формат CHANGE\n";
        } else if (cmd == "RENAME") {
            string oldCenter, newCenter;
            iss >> oldCenter >> newCenter;
            if (!iss.fail()) renameCenter(oldCenter, newCenter);
            else cout << "Неверный формат RENAME\n";
        } else if (cmd == "ABOUT") {
            string region;
            iss >> region;
            if (!iss.fail()) aboutRegion(region);
            else cout << "Неверный формат ABOUT\n";
        } else if (cmd == "ALL") {
            printAll();
        } else {
            cout << "Неизвестная команда\n";
        }
    }
    return 0;
}