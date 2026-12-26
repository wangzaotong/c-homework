#ifndef WEDDING_MONEY_H
#define WEDDING_MONEY_H

#include <iostream>
#include <string>

class Money {
private:
    long long cents;

public:
    Money();
    Money(double yuan);
    explicit Money(long long centsValue, bool fromCents);

    static Money fromString(const std::string& text, bool* ok = nullptr);
    static Money fromCents(long long value);

    long long getCents() const { return cents; }
    double toDouble() const { return static_cast<double>(cents) / 100.0; }
    bool isNegative() const { return cents < 0; }
    std::string toString() const;

    Money operator+(const Money& other) const;
    Money operator-(const Money& other) const;
    Money& operator+=(const Money& other);
    Money& operator-=(const Money& other);

    bool operator==(const Money& other) const;
    bool operator!=(const Money& other) const;
    bool operator<(const Money& other) const;
    bool operator<=(const Money& other) const;
    bool operator>(const Money& other) const;
    bool operator>=(const Money& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Money& money);
    friend std::istream& operator>>(std::istream& is, Money& money);
};

#endif
