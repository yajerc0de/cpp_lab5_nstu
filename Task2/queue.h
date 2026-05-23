#ifndef QUEUE_H
#define QUEUE_H

#include <string>
#include <vector>

using namespace std;

// Структура посетителя в очереди
struct Visitor {
    int duration;       // минуты
    string ticket; // T001, T002...
};

// Структура окна
struct Window {
    int totalTime = 0;
    vector<string> tickets;
};

// Установить количество окон (вызывается один раз в начале)
void setWindowsCount(int count);

// Добавить посетителя в очередь
void enqueue(int duration);

// Распределить всех накопленных посетителей по окнам
void distribute();

#endif