#ifndef WEDDING_CONSOLE_UI_H
#define WEDDING_CONSOLE_UI_H

#include <string>
#include <vector>

class ConsoleUI {
public:
    enum Color {
        Default = 7,
        Magenta = 13,
        Yellow = 14,
        Cyan = 11,
        Green = 10,
        Red = 12,
        White = 15,
        Gray = 8
    };

    static const int WIDTH = 72;

    static void clearScreen();
    static void setColor(int color);
    static void resetColor();
    static void locate(int row, int col);

    static int displayWidth(const std::string& text);
    static std::string padRight(const std::string& text, int width);
    static std::string padLeft(const std::string& text, int width);
    static std::string padCenter(const std::string& text, int width);
    static std::string truncateToWidth(const std::string& text, int width);

    static void drawTitleBar(const std::string& title, const std::string& hint = "");
    static void drawSeparator();
    static void drawBottom();
    static void drawContentLine(const std::string& content, int color = Default);
    static void drawTable(const std::vector<std::string>& headers,
                          const std::vector<std::vector<std::string>>& rows,
                          const std::vector<int>& widths);

    static int showMenu(const std::string& title,
                        const std::vector<std::string>& items,
                        const std::string& hint = "");
    static std::string inputField(const std::string& label,
                                  const std::string& defaultValue = "");
    static void ok(const std::string& message);
    static void err(const std::string& message);
    static void pause();
    static void clearLine();
};

#endif
