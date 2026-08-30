#include "storage.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;
using json = nlohmann::json;

std::vector<Show> loadShows(const std::string& path) {
    std::vector<Show> shows;
    std::ifstream in(path);
    if (!in.is_open()) {
        return shows; // файла нет -> пустой список, это норма
    }
    try {
        json arr = json::parse(in);
        for (const auto& item : arr) {
            Show s;
            s.title           = item.value("title", std::string());
            s.totalEpisodes   = item.value("total", 0);
            s.watchedEpisodes = item.value("watched", 0);
            s.timeEpisodes    = item.value("time", 0);
            shows.push_back(s);
        }
    } catch (const std::exception& e) {
        std::cerr << "Ошибка чтения " << path << ": " << e.what()
                  << " (начато с пустым списком)\n";
        shows.clear();
    }
    return shows;
}

bool saveShows(const std::vector<Show>& shows, const std::string& path) {
    json arr = json::array();
    for (const auto& s : shows) {
        arr.push_back({
            {"title",   s.title},
            {"total",   s.totalEpisodes},
            {"watched", s.watchedEpisodes},
            {"time",    s.timeEpisodes}
        });
    }

    const std::string tmp = path + ".tmp";
    {
        std::ofstream out(tmp, std::ios::trunc);
        if (!out.is_open()) {
            std::cerr << "Ошибка: не удалось открыть " << tmp << " для записи\n";
            return false;
        }
        out << arr.dump(2) << "\n";
        out.flush();
        if (!out) {
            std::cerr << "Ошибка записи в " << tmp << "\n";
            return false;
        }
    }

    std::error_code ec;
    fs::rename(tmp, path, ec);
    if (ec) {
        std::cerr << "Ошибка переименования " << tmp << " -> " << path
                  << ": " << ec.message() << "\n";
        return false;
    }
    return true;
}