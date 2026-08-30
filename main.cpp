#include "tracker.h"
#include "ui.h"
#include "storage.h"
#include <iostream>
#include <string>
#include <vector>

int main () {
    printLogo();
    const std::string DATA_FILE = "data.json";
    std::vector<Show> shows = loadShows(DATA_FILE);
    while (true) {
        std::cout << ui::top("ГЛАВНОЕ МЕНЮ");
        std::cout << ui::row(ui::wheel("1") + "  " + ui::col("Добавить сериал", ui::WHITE)) << "\n";
        std::cout << ui::row(ui::wheel("2") + "  " + ui::col("Добавить просмотренную серию", ui::WHITE)) << "\n";
        std::cout << ui::row(ui::wheel("3") + "  " + ui::col("Показать все сериалы", ui::WHITE)) << "\n";
        std::cout << ui::row(ui::wheel("4") + "  " + ui::col("Показать статистику по сериалу", ui::WHITE)) << "\n";
        std::cout << ui::row(ui::redWheel("0") + "  " + ui::col("Выход", ui::BRED)) << "\n";
        std::cout << ui::bottom() << "\n";
        std::cout << ui::prompt("Выберите действие") << std::flush;
        int choice;
        std::cin >> choice;

        switch (choice) {
            case 1: {
                std::cout << ui::top("ДОБАВЛЕНИЕ СЕРИАЛА");
                std::string title;
                int totalEpisodes;
                int watchedEpisodes;
                int timeEpisodes;
                std::cout << ui::prompt("Название") << std::flush;
                std::getline(std::cin >> std::ws, title);
                std::cout << ui::prompt("Всего серий") << std::flush;
                std::cin >> totalEpisodes;
                std::cout << ui::prompt("Просмотренных серий") << std::flush;
                std::cin >> watchedEpisodes;
                std::cout << ui::prompt("Длительность серии, мин") << std::flush;
                std::cin >> timeEpisodes;
                std::cout << ui::bottom() << "\n";
                Show show {
                    title,
                    totalEpisodes,
                    watchedEpisodes,
                    timeEpisodes
                };
                addShow(shows,show);
                saveShows(shows, DATA_FILE);
                std::cout << ui::ok("Сериал добавлен!") << "\n\n";
                break;
            }
            case 2: {
                std::cout << ui::top("ПРОСМОТРЕННАЯ СЕРИЯ");
                std::string title;
                std::cout << ui::prompt("Название сериала") << std::flush;
                std::getline(std::cin >> std::ws, title);
                std::cout << ui::bottom() << "\n";
                watchEpisode(shows, title);
                saveShows(shows, DATA_FILE);
                std::cout << ui::ok("Отмечено!") << "\n\n";
                break;
            }
            case 3: {
                printShows(shows);
                std::cout << "\n";
                break;
            }
            case 4: {
                std::string title;
                std::cout << ui::prompt("Название") << std::flush;
                std::getline(std::cin >> std::ws, title);
                printStats(shows,title);
                std::cout << "\n";
                break;
            }
            case 0: {
                std::cout << ui::bottom() << "\n";
                std::cout << ui::ok("До встречи! Приятного просмотра!") << "\n";
                return 0;
            }
            default: {
                std::cout << ui::redRow(ui::col("Такого варианта ответа не существует!", ui::BRED)) << "\n\n";
            }
        }
    }
}