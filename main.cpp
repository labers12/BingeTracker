#include "tracker.h"
#include <iostream>
#include <string>
#include <vector>

int main () {
    printLogo();
    std::vector<Show> shows;
    while (true) {
        int choice;
        std::cout << "1. Добавить сериал" << "\n";
        std::cout << "2. Добавить просмотренную серию" << "\n";
        std::cout << "3. Показать все сериалы" << "\n";
        std::cout << "4. показать статистику по сериалу" << "\n";
        std::cout << "0. Выход" << "\n";
        std::cout << "........." << "\n";
        std::cin >> choice;

        switch (choice) {
            case 1: {
                std::cout << "........." << "\n";
                std::string title;
                int totalEpisodes;
                int watchedEpisodes;
                int timeEpisodes;
                std::cout << "Название: ";
                std::getline(std::cin >> std::ws, title);
                std::cout << "Всего серий: ";
                std::cin >> totalEpisodes;
                std::cout << "Просмотренных серий: ";
                std::cin >> watchedEpisodes;
                std::cout << "Длительность серии: ";
                std::cin >> timeEpisodes;
                Show show {
                    title,
                    totalEpisodes,
                    watchedEpisodes,
                    timeEpisodes
                };
                addShow(shows,show);
                break;
            }
            case 2: {
                std::cout << "........." << "\n";
                std::string title;
                std::cout << "Название сериала: ";
                std::getline(std::cin >> std::ws, title);
                watchEpisode(shows, title);
                break;
            }
            case 3: {
                std::cout << "........." << "\n";
                printShows(shows);
                break;
            }
            case 4: {
                std::cout << "........." << "\n";
                std::string title;
                std::cout << "Название: ";
                std::getline(std::cin >> std::ws, title);
                printStats(shows,title);
                break;
            }
            case 0: {
                return 0;
            }
            default: {
                std::cout << "........." << "\n";
                std::cout << "Такого варианта ответа не существует!" << std::endl;
            }
        }
    }
}