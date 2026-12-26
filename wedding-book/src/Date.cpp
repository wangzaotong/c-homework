#include "Date.h"

#include <cstdio>
#include <sstream>

Date::Date() : year(2000), month(1), day(1), validFlag(true) {}

Date::Date(int y, int m, int d) : year(y), month(m), day(d), validFlag(false) {
    if (isValid(year, month, day)) {
        validFlag = true;
    } else {
        year = 2000;
        month = 1;
        day = 1;
    }
}

Date::Date(const std::string& text) : year(2000), month(1), day(1), validFlag(false) {
    int y = 0, m = 0, d = 0;
    char dash1 = 0, dash2 = 0;
    std::istringstream iss(text);
    if (iss >> y >> dash1 >> m >> dash2 >> d && dash1 == '-' && dash2 == '-' &&
        isValid(y, m, d)) {
        year = y;
        month = m;
        day = d;
        validFlag = true;
    }
}

bool Date::isLeapYear(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int Date::daysInMonth(int y, int m) {
    static const int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m < 1 || m > 12) return 0;
    if (m == 2 && isLeapYear(y)) return 29;
    return days[m];
}

bool Date::isValid(int y, int m, int d) {
    if (y < 1 || y > 9999) return false;
    if (m < 1 || m > 12) return false;
    return d >= 1 && d <= daysInMonth(y, m);
}

std::string Date::toString() const {
    char buffer[16];
    std::snprintf(buffer, sizeof(buffer), "%04d-%02d-%02d", year, month, day);
    return std::string(buffer);
}

bool Date::operator<(const Date& other) const {
    if (year != other.year) return year < other.year;
    if (month != other.month) return month < other.month;
    return day < other.day;
}

bool Date::operator==(const Date& other) const {
    return year == other.year && month == other.month && day == other.day;
}

bool Date::operator!=(const Date& other) const {
    return !(*this == other);
}

bool Date::operator<=(const Date& other) const {
    return *this < other || *this == other;
}

bool Date::operator>(const Date& other) const {
    return other < *this;
}

bool Date::operator>=(const Date& other) const {
    return other <= *this;
}

std::ostream& operator<<(std::ostream& os, const Date& date) {
    os << date.toString();
    return os;
}

std::istream& operator>>(std::istream& is, Date& date) {
    std::string text;
    is >> text;
    Date parsed(text);
    if (parsed.valid()) {
        date = parsed;
    } else {
        is.setstate(std::ios::failbit);
    }
    return is;
}
