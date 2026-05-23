#include "regions.h"
#include <iostream>
#include <map>
#include <set>

using namespace std;

// Регион -> административный центр
static map<string, string> regionToCenter;
// Множество всех используемых центров (для проверки уникальности)
static set<string> allCenters;

void changeRegion(const string& region, const string& center) {
    // Проверка: регион уже существует?
    if (regionToCenter.find(region) != regionToCenter.end()) {
        cout << "Ошибка: Регион " << region << " уже создан\n";
        return;
    }
    // Проверка: центр уже используется другим регионом?
    if (allCenters.find(center) != allCenters.end()) {
        cout << "Ошибка: " << center << " уже является административным центром другого региона\n";
        return;
    }
    // Создаём
    regionToCenter[region] = center;
    allCenters.insert(center);
    cout << "Новый регион " << region << " с административным центром " << center << "\n";
}

void renameCenter(const string& oldCenter, const string& newCenter) {
    // Проверка: старый центр существует?
    if (allCenters.find(oldCenter) == allCenters.end()) {
        cout << "Ошибка: Административный центр " << oldCenter << " не найден\n";
        return;
    }
    // Запрет переименования в то же самое
    if (oldCenter == newCenter) {
        cout << "Ошибка: Нельзя переименовать " << oldCenter << " в то же название\n";
        return;
    }
    // Проверка: новый центр не должен уже существовать
    if (allCenters.find(newCenter) != allCenters.end()) {
        cout << "Ошибка: " << newCenter << " уже является административным центром другого региона\n";
        return;
    }
    // Находим регион, у которого был oldCenter, и меняем центр
    for (auto& pair : regionToCenter) {
        if (pair.second == oldCenter) {
            pair.second = newCenter;
            break;
        }
    }
    // Обновляем множества
    allCenters.erase(oldCenter);
    allCenters.insert(newCenter);
    cout << "Административный центр " << oldCenter << " переименован в административный центр " << newCenter << "\n";
}

void aboutRegion(const string& region) {
    auto it = regionToCenter.find(region);
    if (it == regionToCenter.end()) {
        cout << "Ошибка: Регион " << region << " не найден\n";
    } else {
        cout << "Регион " << region << " имеет административный центр " << it->second << "\n";
    }
}

void printAll() {
    if (regionToCenter.empty()) {
        cout << "Нет зарегистрированных регионов\n";
        return;
    }
    bool first = true;
    for (const auto& pair : regionToCenter) {
        if (!first) cout << ", ";
        cout << pair.first << " - " << pair.second;
        first = false;
    }
    cout << endl;
}