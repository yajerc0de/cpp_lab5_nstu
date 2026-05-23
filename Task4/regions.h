#ifndef REGIONS_H
#define REGIONS_H

#include <string>

using namespace std;

// Основные функции
void changeRegion(const string& region, const string& center);
void renameCenter(const string& oldCenter, const string& newCenter);
void aboutRegion(const string& region);
void printAll();

#endif