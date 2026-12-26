#include "ConsoleUI.h"

#include <cstdlib>
#include <iostream>
#include <limits>
#include <sstream>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

std::string repeatText(const std::string& text, int count) {
    std::string result;
    for (int i = 0; i < count; ++i) result += text;
    return result;
}

std::string trimInput(const std::string& text) {
    std::size_t begin = 0;
    while (begin < text.size() && (text[begin] == ' ' || text[begin] == '\t' || text[begin] == '\r')) {
        ++begin;
    }
    std::size_t end = text.size();
    while (end > begin && (text[end - 1] == ' ' || text[end - 1] == '\t' || text[end - 1] == '\r')) {
        --end;
    }
    return text.substr(begin, end - begin);
}

}  // namespace

void ConsoleUI::clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

void ConsoleUI::setColor(int color) {
#ifdef _WIN32
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    if (handle != INVALID_HANDLE_VALUE) {
        SetConsoleTextAttribute(handle, static_cast<WORD>(color));
    }
#else
    (void)color;
#endif
}

void ConsoleUI::resetColor() {
    setColor(Default);
}

void ConsoleUI::locate(int row, int col) {
#ifdef _WIN32
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    if (handle != INVALID_HANDLE_VALUE) {
        COORD coord;
        coord.X = static_cast<SHORT>(col);
        coord.Y = static_cast<SHORT>(row);
        SetConsoleCursorPosition(handle, coord);
    }
#else
    std::cout << "\033[" << row << ";" << col << "H";
#endif
}

int ConsoleUI::displayWidth(const std::string& text) {
    int width = 0;
    std::size_t i = 0;
    while (i < text.size()) {
        unsigned char c = static_cast<unsigned char>(text[i]);
        if (c < 0x80) {
            ++width;
            ++i;
        } else if ((c & 0xE0) == 0xC0) {
            width += 1;
            i += 2;
        } else if ((c & 0xF0) == 0xE0) {
            width += 2;
            i += 3;
        } else if ((c & 0xF8) == 0xF0) {
            width += 2;
            i += 4;
        } else {
            ++width;
            ++i;
        }
    }
    return width;
}

std::string ConsoleUI::truncateToWidth(const std::string& text, int width) {
    if (width <= 0) return "";
    if (displayWidth(text) <= width) return text;
    std::string result;
    int used = 0;
    std::size_t i = 0;
    while (i < text.size()) {
        unsigned char c = static_cast<unsigned char>(text[i]);
        int charBytes = 1;
        int charWidth = 1;
        if ((c & 0xE0) == 0xC0) { charBytes = 2; charWidth = 1; }
        else if ((c & 0xF0) == 0xE0) { charBytes = 3; charWidth = 2; }
        else if ((c & 0xF8) == 0xF0) { charBytes = 4; charWidth = 2; }
        if (used + charWidth > width) break;
        result.append(text, i, charBytes);
        used += charWidth;
        i += charBytes;
    }
    return result;
}

std::string ConsoleUI::padRight(const std::string& text, int width) {
    std::string clipped = truncateToWidth(text, width);
    int padding = width - displayWidth(clipped);
    if (padding < 0) padding = 0;
    return clipped + std::string(static_cast<std::size_t>(padding), ' ');
}

std::string ConsoleUI::padLeft(const std::string& text, int width) {
    std::string clipped = truncateToWidth(text, width);
    int padding = width - displayWidth(clipped);
    if (padding < 0) padding = 0;
    return std::string(static_cast<std::size_t>(padding), ' ') + clipped;
}

std::string ConsoleUI::padCenter(const std::string& text, int width) {
    std::string clipped = truncateToWidth(text, width);
    int padding = width - displayWidth(clipped);
    if (padding < 0) padding = 0;
    int left = padding / 2;
    int right = padding - left;
    return std::string(static_cast<std::size_t>(left), ' ') + clipped +
           std::string(static_cast<std::size_t>(right), ' ');
}

void ConsoleUI::drawTitleBar(const std::string& title, const std::string& hint) {
    setColor(Magenta);
    std::cout << "┌" << repeatText("─", WIDTH - 2) << "┐\n";
    std::cout << "│" << padCenter(title, WIDTH - 2) << "│\n";
    if (!hint.empty()) {
        std::cout << "│" << padRight("  " + hint, WIDTH - 2) << "│\n";
    }
    std::cout << "├" << repeatText("─", WIDTH - 2) << "┤\n";
    resetColor();
}

void ConsoleUI::drawSeparator() {
    setColor(Gray);
    std::cout << "├" << repeatText("─", WIDTH - 2) << "┤\n";
    resetColor();
}

void ConsoleUI::drawBottom() {
    setColor(Gray);
    std::cout << "└" << repeatText("─", WIDTH - 2) << "┘\n";
    resetColor();
}

void ConsoleUI::drawContentLine(const std::string& content, int color) {
    setColor(color);
    std::cout << "│" << padRight(content, WIDTH - 2) << "│\n";
    resetColor();
}

void ConsoleUI::drawTable(const std::vector<std::string>& headers,
                          const std::vector<std::vector<std::string>>& rows,
                          const std::vector<int>& widths) {
    if (headers.empty() || widths.empty()) return;
    std::string border = "+";
    for (int width : widths) {
        border += repeatText("-", width + 2) + "+";
    }

    setColor(Cyan);
    std::cout << border << "\n";
    std::cout << "|";
    for (std::size_t i = 0; i < headers.size() && i < widths.size(); ++i) {
        std::cout << " " << padCenter(headers[i], widths[i]) << " |";
    }
    std::cout << "\n" << border << "\n";
    resetColor();

    for (const std::vector<std::string>& row : rows) {
        std::cout << "|";
        for (std::size_t i = 0; i < widths.size(); ++i) {
            std::string cell = i < row.size() ? row[i] : "";
            std::cout << " " << padRight(cell, widths[i]) << " |";
        }
        std::cout << "\n";
    }
    setColor(Gray);
    std::cout << border << "\n";
    resetColor();
}

int ConsoleUI::showMenu(const std::string& title,
                        const std::vector<std::string>& items,
                        const std::string& hint) {
    while (true) {
        drawTitleBar(title, hint);
        for (std::size_t i = 0; i < items.size(); ++i) {
            drawContentLine("  " + items[i], Yellow);
        }
        drawBottom();
        std::cout << "请选择: ";
        std::string input;
        if (!std::getline(std::cin, input)) return -1;
        input = trimInput(input);
        if (input.empty()) {
            err("无效输入，请输入数字选项");
            continue;
        }
        std::istringstream iss(input);
        int choice = 0;
        char extra = 0;
        if (!(iss >> choice) || (iss >> extra)) {
            err("无效输入，请输入数字选项");
            continue;
        }
        return choice;
    }
}

std::string ConsoleUI::inputField(const std::string& label,
                                  const std::string& defaultValue) {
    if (defaultValue.empty()) {
        std::cout << label << ": ";
    } else {
        std::cout << label << " [" << defaultValue << "]: ";
    }
    std::string input;
    if (!std::getline(std::cin, input)) return defaultValue;
    input = trimInput(input);
    return input.empty() ? defaultValue : input;
}

void ConsoleUI::ok(const std::string& message) {
    setColor(Green);
    std::cout << "[成功] " << message << "\n";
    resetColor();
}

void ConsoleUI::err(const std::string& message) {
    setColor(Red);
    std::cout << "[错误] " << message << "\n";
    resetColor();
}

void ConsoleUI::pause() {
    std::cout << "按回车键继续...";
    std::string dummy;
    std::getline(std::cin, dummy);
}

void ConsoleUI::clearLine() {
    std::cout << "\r" << std::string(static_cast<std::size_t>(WIDTH), ' ') << "\r";
}
