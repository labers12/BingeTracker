#include "tracker.h"
#include "ui.h"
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
    if (shows.empty()) {
        std::cout << ui::top("МОИ СЕРИАЛЫ")
                  << ui::row(ui::col("Список сериалов пуст. Добавь первый!", ui::DIM))
                  << "\n";
        std::cout << ui::bottom() << "\n";
        return;
    }
    std::cout << ui::top("МОИ СЕРИАЛЫ") << std::flush;
    int n = 1;
    for (const auto& show : shows) {
        std::cout << ui::row(
            ui::col(std::to_string(n++) + ". ", ui::YELLOW)
            + ui::bold(show.title)
            + "  " + ui::bar(show.watchedEpisodes, show.totalEpisodes)
            + ui::dim("(" + std::to_string(show.watchedEpisodes) + "/"
                      + std::to_string(show.totalEpisodes) + ")")
        ) << "\n";
    }
    std::cout << ui::bottom() << "\n";
}
void printStats(const std::vector<Show>& shows, const std::string& title_) {
    for (const auto& show : shows) {
        if (show.title == title_) {
            int remaining = show.totalEpisodes - show.watchedEpisodes;
            int minutes = remaining * show.timeEpisodes;
            std::cout << ui::top("СТАТИСТИКА") << std::flush;
            std::cout << ui::row(ui::bold(ui::col(show.title, ui::BCYAN))) << "\n";
            std::cout << ui::row(ui::dim("Всего серий:        ")
                    + ui::bold(std::to_string(show.totalEpisodes))) << "\n";
            std::cout << ui::row(ui::dim("Просмотрено серий:  ")
                    + ui::bold(std::to_string(show.watchedEpisodes))) << "\n";
            std::cout << ui::row(ui::dim("Длительность серии: ")
                    + ui::bold(std::to_string(show.timeEpisodes))
                    + ui::dim(" мин")) << "\n";
            std::cout << ui::row(ui::dim("Прогресс:           ")
                    + ui::bar(show.watchedEpisodes, show.totalEpisodes)) << "\n";
            std::cout << ui::row(ui::col("Осталось серий: ", ui::BYELLOW)
                    + ui::bold(std::to_string(remaining))) << "\n";
            std::cout << ui::row(ui::col("Осталось минут:  ", ui::BRED)
                    + ui::bold(std::to_string(minutes)) + ui::dim(" мин")) << "\n";
            std::cout << ui::bottom() << "\n";
            break;
        }
    }
}
void printLogo() {
    std::cout << ui::BMAGENTA << R"txt(
 ██████╗ ██╗███╗   ██╗ ██████╗ ███████╗    ████████╗██████╗  █████╗  ██████╗██╗  ██╗███████╗██████╗
 ██╔══██╗██║████╗  ██║██╔════╝ ██╔════╝       ██╔═══╝██╔══██╗██╔══██╗██╔════╝██║ ██╔╝██╔════╝██╔══██╗
 ██████╔╝██║██╔██╗ ██║██║  ███╗█████╗          ██║   ██████╔╝███████║██║     █████╔╝ █████╗  ██████╔╝
 ██╔══██╗██║██║╚██╗██║██║   ██║██╔══╝          ██║   ██╔══██╗██╔══██║██║     ██╔═██╗ ██╔══╝  ██╔══██╗
 ██████╔╝██║██║ ╚████║╚██████╔╝███████╗         ██║   ██║  ██║██║  ██║╚██████╗██║  ██╗███████╗██║  ██║
 ╚═════╝ ╚═╝╚═╝  ╚═══╝ ╚═════╝ ╚══════╝         ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═╝ ╚═════╝╚═╝  ╚═╝╚══════╝╚═╝  ╚═╝
)txt" << ui::RESET
              << ui::dim("  Твой персональный трекер сериалов\n") << "\n";
}