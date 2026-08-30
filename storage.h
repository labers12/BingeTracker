#pragma once
#include <vector>
#include <string>
#include "show.h"

// Персистентное хранение сериалов в JSON-файле.
// Загрузка: отсутствующий или повреждённый файл -> пустой вектор (без падения).
// Сохранение: атомарно через временный файл + rename (POSIX-перезапись).

std::vector<Show> loadShows(const std::string& path);
bool saveShows(const std::vector<Show>& shows, const std::string& path);