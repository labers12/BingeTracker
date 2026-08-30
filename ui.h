#pragma once
// ============================================================================
//  ui.h - чисто декоративный слой для терминального UI.
//  НЕ содержит логики: только ANSI-цвета, рамочки и прогресс-бары.
//  Все принимаемые значения вычисляются вызывающим кодом.
// ============================================================================
#include <string>
#include <sstream>

namespace ui {

// ---- базовые ANSI-последовательности (совместимы с Terminal / iTerm / xterm)
inline const char* RESET   = "\033[0m";
inline const char* BOLD    = "\033[1m";
inline const char* DIM     = "\033[2m";

inline const char* RED     = "\033[31m";
inline const char* GREEN   = "\033[32m";
inline const char* YELLOW  = "\033[33m";
inline const char* BLUE    = "\033[34m";
inline const char* MAGENTA = "\033[35m";
inline const char* CYAN    = "\033[36m";
inline const char* WHITE   = "\033[37m";
inline const char* BRED    = "\033[91m";
inline const char* BGREEN  = "\033[92m";
inline const char* BYELLOW = "\033[93m";
inline const char* BBULE   = "\033[94m";
inline const char* BMAGENTA= "\033[95m";
inline const char* BCYAN   = "\033[96m";

// ---- повторить UTF-8-строку N раз
inline std::string repeat(int n, const std::string& s) {
    std::string out;
    for (int i = 0; i < n; ++i) out += s;
    return out;
}

// ---- красители
inline std::string paint(const std::string& s, const char* color) {
    return std::string(color) + s + RESET;
}
inline std::string bold(const std::string& s) {
    return std::string(BOLD) + s + RESET;
}
inline std::string dim(const std::string& s) {
    return std::string(DIM) + s + RESET;
}
inline std::string col(const std::string& s, const char* color) {
    return std::string(color) + s + RESET;
}

// ---- рамка: верх/низ с произвольной подписью (до ~52 символов)
inline std::string top(const std::string& title = "") {
    std::ostringstream os;
    os << MAGENTA << "╭──" << BYELLOW << BOLD << " " << title
       << RESET << MAGENTA << " " << repeat(48 - title.size(), "─")
       << "─╮" << RESET << "\n";
    return os.str();
}
inline std::string bottom() {
    return std::string(MAGENTA) + "╰" + repeat(55, "─") + "╯" + RESET;
}

// ---- боковая рамка для строки
inline std::string row(const std::string& s) {
    return std::string(MAGENTA) + "│ " + RESET + s;
}
// строка рамки, залитая красным (для ошибок в default-ветке)
inline std::string redRow(const std::string& s) {
    return std::string(BRED) + "│ " + RESET + s;
}

// ---- номер пункта меню в жёлтом "ромбе"
inline std::string wheel(const std::string& n) {
    return std::string(YELLOW) + "[ " + n + " ]" + RESET;
}
inline std::string redWheel(const std::string& n) {
    return std::string(BRED) + "[ " + n + " ]" + RESET;
}

// ---- подсказка ввода "  ❯ Текст »
inline std::string prompt(const std::string& label) {
    return std::string(CYAN) + "  ❯ " + RESET + bold(label)
         + std::string(CYAN) + " » " + RESET;
}

// ---- сообщение об успехе "_✓_"
inline std::string ok(const std::string& msg) {
    return std::string(GREEN) + " ✔ " + RESET + bold(msg);
}

// ---- прогресс-бар из блоков █ / ░
inline std::string bar(int watch, int total, int width = 22) {
    const std::string full = repeat(width, "█");
    const std::string empty = repeat(width, "░");
    if (total <= 0) {
        return std::string(GREEN) + "[" + empty + "]" + RESET
             + " " + dim("0%");
    }
    float pct = (float)watch / (float)total;
    if (pct > 1.0f) pct = 1.0f;
    int filled = (int)(pct * width);
    if (filled > width) filled = width;
    std::string fs = filled > 0 ? repeat(filled, "█") : "";
    const char* c = (filled == width) ? BGREEN : (pct >= 0.5f ? BYELLOW : BCYAN);
    std::ostringstream os;
    os << bold(std::string(c) + "[" + fs + empty.substr(filled) + "]" + RESET)
       << " " << YELLOW << (int)(pct * 100) << RESET << "% ";
    return os.str();
}

} // namespace ui