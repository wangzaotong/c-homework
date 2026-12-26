#include "Money.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <sstream>

Money::Money() : cents(0) {}

Money::Money(double yuan) : cents(0) {
    cents = static_cast<long long>(std::llround(yuan * 100.0));
}

Money::Money(long long centsValue, bool) : cents(centsValue) {}

Money Money::fromCents(long long value) {
    return Money(value, true);
}

Money Money::fromString(const std::string& text, bool* ok) {
    std::string cleaned;
    for (char ch : text) {
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n' && ch != ',') {
            cleaned.push_back(ch);
        }
    }
    if (cleaned.empty()) {
        if (ok) *ok = false;
        return Money();
    }

    bool negative = false;
    std::size_t pos = 0;
    if (cleaned.size() >= 3 &&
        static_cast<unsigned char>(cleaned[0]) == 0xC2 &&
        static_cast<unsigned char>(cleaned[1]) == 0xA5) {
        pos = 2;
    } else if (cleaned.size() >= 3 &&
               static_cast<unsigned char>(cleaned[0]) == 0xEF &&
               static_cast<unsigned char>(cleaned[1]) == 0xBF &&
               static_cast<unsigned char>(cleaned[2]) == 0xA5) {
        pos = 3;
    }
    if (pos < cleaned.size() && (cleaned[pos] == '+' || cleaned[pos] == '-')) {
        negative = cleaned[pos] == '-';
        ++pos;
    }
    if (pos >= cleaned.size()) {
        if (ok) *ok = false;
        return Money();
    }

    long long whole = 0;
    bool hasDigit = false;
    while (pos < cleaned.size() && cleaned[pos] >= '0' && cleaned[pos] <= '9') {
        hasDigit = true;
        whole = whole * 10 + (cleaned[pos] - '0');
        ++pos;
    }

    long long fraction = 0;
    int fractionDigits = 0;
    if (pos < cleaned.size() && cleaned[pos] == '.') {
        ++pos;
        while (pos < cleaned.size() && cleaned[pos] >= '0' && cleaned[pos] <= '9') {
            if (fractionDigits < 2) {
                fraction = fraction * 10 + (cleaned[pos] - '0');
                ++fractionDigits;
            } else if (fractionDigits == 2) {
                int extra = cleaned[pos] - '0';
                if (extra >= 5) fraction += 1;
                ++fractionDigits;
            }
            ++pos;
        }
    }

    if (!hasDigit || pos != cleaned.size()) {
        if (ok) *ok = false;
        return Money();
    }
    while (fractionDigits < 2) {
        fraction *= 10;
        ++fractionDigits;
    }

    long long total = whole * 100 + fraction;
    if (negative) total = -total;
    if (ok) *ok = true;
    return Money::fromCents(total);
}

std::string Money::toString() const {
    long long value = cents;
    bool negative = value < 0;
    if (negative) value = -value;
    char buffer[64];
    std::snprintf(buffer, sizeof(buffer), "%s¥%lld.%02lld",
                  negative ? "-" : "", value / 100, value % 100);
    return std::string(buffer);
}

Money Money::operator+(const Money& other) const {
    return Money::fromCents(cents + other.cents);
}

Money Money::operator-(const Money& other) const {
    return Money::fromCents(cents - other.cents);
}

Money& Money::operator+=(const Money& other) {
    cents += other.cents;
    return *this;
}

Money& Money::operator-=(const Money& other) {
    cents -= other.cents;
    return *this;
}

bool Money::operator==(const Money& other) const { return cents == other.cents; }
bool Money::operator!=(const Money& other) const { return cents != other.cents; }
bool Money::operator<(const Money& other) const { return cents < other.cents; }
bool Money::operator<=(const Money& other) const { return cents <= other.cents; }
bool Money::operator>(const Money& other) const { return cents > other.cents; }
bool Money::operator>=(const Money& other) const { return cents >= other.cents; }

std::ostream& operator<<(std::ostream& os, const Money& money) {
    os << money.toString();
    return os;
}

std::istream& operator>>(std::istream& is, Money& money) {
    std::string text;
    is >> text;
    bool ok = false;
    Money parsed = Money::fromString(text, &ok);
    if (ok) {
        money = parsed;
    } else {
        is.setstate(std::ios::failbit);
    }
    return is;
}
