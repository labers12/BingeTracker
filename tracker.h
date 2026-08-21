#pragma once
#include <vector>
#include "show.h"

void addShow(std::vector<Show>& shows, const Show& show_);
void watchEpisode(std::vector<Show>& shows, const std::string& title_);
void printShows(const std::vector<Show>& shows);
void printStats(const std::vector<Show>& shows, const std::string& title_);
void printLogo();