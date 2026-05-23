#include "queue.h"
#include <iostream>
#include <iomanip>
#include <sstream>

using namespace std;

static int windowsCount = 0;
static vector<Visitor> waitingQueue; // очередь нераспределённых посетителей
static int nextTicketNumber = 1;

void setWindowsCount(int count) {
    windowsCount = count;
}

void enqueue(int duration) {
    if (duration <= 0) {
        cout << "Ошибка: продолжительность должна быть положительной\n";
        return;
    }
    // Формируем номер талона T001, T002...
    ostringstream oss;
    oss << "T" << setw(3) << setfill('0') << nextTicketNumber++;
    string ticket = oss.str();

    waitingQueue.push_back({duration, ticket});
    cout << ticket << endl; // согласно примеру выводим номер талона
}

void distribute() {
    if (windowsCount <= 0) {
        cout << "Ошибка: количество окон не задано\n";
        return;
    }

    // Инициализируем окна
    vector<Window> windows(windowsCount);

    // Распределяем каждого посетителя
    for (const auto& visitor : waitingQueue) {
        // Находим окно с минимальной суммарной загрузкой
        // (при равенстве – с меньшим номером)
        int bestIndex = 0;
        for (int i = 1; i < windowsCount; ++i) {
            if (windows[i].totalTime < windows[bestIndex].totalTime) {
                bestIndex = i;
            }
        }
        // Добавляем посетителя в это окно
        windows[bestIndex].totalTime += visitor.duration;
        windows[bestIndex].tickets.push_back(visitor.ticket);
    }

    // Вывод результатов
    for (int i = 0; i < windowsCount; ++i) {
        cout << "Окно " << (i + 1) << " (" << windows[i].totalTime << " минут): ";
        bool first = true;
        for (const auto& t : windows[i].tickets) {
            if (!first) cout << ", ";
            cout << t;
            first = false;
        }
        cout << endl;
    }
}