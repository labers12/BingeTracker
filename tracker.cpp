#include "tracker.h"
#include <iostream>

void addShow(std::vector<Show>& shows, const Show& show_) {
    shows.push_back(show_);
}
void watchEpisode(std::vector<Show>& shows, const std::string& title_) {
    for (auto& show : shows) {
        if (show.title == title_) {
            if (show.watchedEpisodes < show.totalEpisodes) {
                ++show.watchedEpisodes;
                break;
            }
        }
    }
}
void printShows(const std::vector<Show>& shows) {
    for (const auto& show : shows) {
        std::cout << show.title << std::endl;
    }
}
void printStats(const std::vector<Show>& shows, const std::string& title_) {
    for (const auto& show : shows) {
        if (show.title == title_) {
            int remaining = show.totalEpisodes - show.watchedEpisodes;
            int minutes = remaining * show.timeEpisodes;
            std::cout << "......." << "\n";
            std::cout << show.title << "\n";
            std::cout << "Всего серий: " <<show.totalEpisodes << "\n";
            std::cout << "Просмотрено серий: " << show.watchedEpisodes << "\n";
            std::cout << "Длительность серии: " << show.timeEpisodes << "\n";
            std::cout << "Осталось серий: " << remaining << "\n";
            std::cout << "Осталось минут: " << minutes << "\n";
            std::cout << "......." << "\n";
            break;
        }
    }
}
void printLogo() {
    std::cout << R"(
  ____  _                 _____               _
 | __ )(_)_ __   __ _  __|_   _| __ __ _  ___| | _____ _ __
 |  _ \| | '_ \ / _` |/ _ \| || '__/ _` |/ __| |/ / _ \ '__|
 | |_) | | | | | (_| |  __/| || | | (_| | (__|   <  __/ |
 |____/|_|_| |_|\__, |\___||_||_|  \__,_|\___|_|\_\___|_|
                |___/
)" << '\n';
}