#ifndef WEDDING_DATE_H
#define WEDDING_DATE_H

#include <iostream>
#include <string>

class Date {
private:
    int year;
    int month;
    int day;
    bool validFlag;

    static bool isLeapYear(int y);
    static int daysInMonth(int y, int m);
    static bool isValid(int y, int m, int d);

public:
    Date();
    Date(int y, int m, int d);
    Date(const std::string& text);

    int getYear() const { return year; }
    int getMonth() const { return month; }
    int getDay() const { return day; }

    bool valid() const { return validFlag; }
    std::string toString() const;

    bool operator<(const Date& other) const;
    bool operator==(const Date& other) const;
    bool operator!=(const Date& other) const;
    bool operator<=(const Date& other) const;
    bool operator>(const Date& other) const;
    bool operator>=(const Date& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Date& date);
    friend std::istream& operator>>(std::istream& is, Date& date);
};

#endif
