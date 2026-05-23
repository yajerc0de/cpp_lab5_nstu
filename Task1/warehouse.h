#ifndef WAREHOUSE_H
#define WAREHOUSE_H

#include <string>
#include <unordered_map>
#include <set>

using namespace std;

struct Cell {
    string product;
    int quantity = 0;
    bool empty() const { return quantity == 0; }
};

// инициализация склада (генерация всех адресов согласно варианту 7)
void initWarehouse();

// команды
void addProduct(const string& product, int amount, const string& address);
void removeProduct(const string& product, int amount, const string& address);
void printInfo();

#endif