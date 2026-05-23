#include "warehouse.h"
#include <iostream>
#include <iomanip>
#include <map>
#include <sstream>

using namespace std;

// ========== Конфигурация варианта 7 ==========
const int ZONES = 2;               // A, Б
const int RACKS_PER_ZONE = 11;     // 1..11
const int SECTIONS_PER_RACK = 5;   // 1..5
const int SHELVES_PER_SECTION = 4; // 1..4
const int MAX_UNITS_PER_CELL = 10;

// Хранилище: адрес -> ячейка
static map<string, Cell> warehouse;
// Все возможные адреса (для списка пустых ячеек)
static set<string> allAddresses;

// Генерация адреса: зона + две цифры стеллажа + секция + полка
static string makeAddress(char zone, int rack, int section, int shelf) {
    ostringstream oss;
    oss << zone << setw(2) << setfill('0') << rack << section << shelf;
    return oss.str();
}

void initWarehouse() {
    char zones[] = {'A', 'B'}; // A и Б (используем латиницу B для простоты)
    for (char z : zones) {
        for (int r = 1; r <= RACKS_PER_ZONE; ++r) {
            for (int s = 1; s <= SECTIONS_PER_RACK; ++s) {
                for (int p = 1; p <= SHELVES_PER_SECTION; ++p) {
                    string addr = makeAddress(z, r, s, p);
                    allAddresses.insert(addr);
                    warehouse[addr] = Cell{"", 0};
                }
            }
        }
    }
}

void addProduct(const string& product, int amount, const string& address) {
    auto it = warehouse.find(address);
    if (it == warehouse.end()) {
        cout << "Ошибка: Адрес " << address << " не существует\n";
        return;
    }
    Cell& cell = it->second;
    if (!cell.empty() && cell.product != product) {
        cout << "Ошибка: Ячейка " << address << " занята товаром " << cell.product << "\n";
        return;
    }
    if (cell.quantity + amount > MAX_UNITS_PER_CELL) {
        cout << "Ошибка: Превышена вместимость ячейки (максимум " << MAX_UNITS_PER_CELL << ")\n";
        return;
    }
    if (cell.empty()) cell.product = product;
    cell.quantity += amount;
    cout << "Добавлено " << amount << " " << product << " в " << address << "\n";
}

void removeProduct(const string& product, int amount, const string& address) {
    auto it = warehouse.find(address);
    if (it == warehouse.end()) {
        cout << "Ошибка: Адрес " << address << " не существует\n";
        return;
    }
    Cell& cell = it->second;
    if (cell.empty()) {
        cout << "Ошибка: Ячейка " << address << " пуста\n";
        return;
    }
    if (cell.product != product) {
        cout << "Ошибка: Товар " << product << " не найден в ячейке " << address << "\n";
        return;
    }
    if (cell.quantity < amount) {
        cout << "Ошибка: Недостаточно товаров для удаления\n";
        return;
    }
    cell.quantity -= amount;
    cout << "Удалено " << amount << " " << product << " (остаток: " << cell.quantity << ")\n";
    if (cell.quantity == 0) cell.product = "";
}

void printInfo() {
    int totalCells = allAddresses.size();
    int totalCapacity = totalCells * MAX_UNITS_PER_CELL;
    int totalOccupiedUnits = 0;

    // Для зон: количество ячеек и занятость (в единицах товара)
    map<char, int> zoneCells, zoneOccupiedUnits;
    char zones[] = {'A', 'B'};
    for (char z : zones) zoneCells[z] = 0;

    for (const auto& addr : allAddresses) {
        char zone = addr[0];
        zoneCells[zone]++;
        int qty = warehouse[addr].quantity;
        totalOccupiedUnits += qty;
        zoneOccupiedUnits[zone] += qty;
    }

    double totalPercent = (totalCapacity == 0) ? 0.0 : (100.0 * totalOccupiedUnits / totalCapacity);
    cout << fixed << setprecision(2);
    cout << "Загруженность склада: " << totalPercent << " %\n";

    for (char z : zones) {
        int cap = zoneCells[z] * MAX_UNITS_PER_CELL;
        double percent = (cap == 0) ? 0.0 : (100.0 * zoneOccupiedUnits[z] / cap);
        cout << "Загруженность зоны " << z << ": " << percent << " %\n";
    }

    // Заполненные ячейки
    cout << "\nЗаполненные ячейки:\n";
    bool hasFilled = false;
    for (const auto& addr : allAddresses) {
        const Cell& cell = warehouse[addr];
        if (!cell.empty()) {
            cout << "  " << addr << ": " << cell.product << " (" << cell.quantity << ")\n";
            hasFilled = true;
        }
    }
    if (!hasFilled) cout << "  нет\n";

    // Пустые ячейки
    cout << "\nПустые ячейки:\n";
    bool hasEmpty = false;
    for (const auto& addr : allAddresses) {
        if (warehouse[addr].empty()) {
            cout << "  " << addr << "\n";
            hasEmpty = true;
        }
    }
    if (!hasEmpty) cout << "  нет\n";
}