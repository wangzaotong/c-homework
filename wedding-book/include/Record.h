#ifndef WEDDING_RECORD_H
#define WEDDING_RECORD_H

#include <iostream>
#include <string>
#include "Date.h"
#include "Money.h"

enum class Relation {
    Relative = 0,
    Friend = 1,
    Colleague = 2,
    Classmate = 3,
    Neighbor = 4,
    Other = 5
};

enum class ExpenseCategory {
    Venue = 0,
    Catering = 1,
    Wedding = 2,
    Clothing = 3,
    Transport = 4,
    Other = 5
};

std::string relationToString(Relation relation);
bool relationFromString(const std::string& text, Relation& out);
std::string expenseCategoryToString(ExpenseCategory category);
bool expenseCategoryFromString(const std::string& text, ExpenseCategory& out);

class Record {
protected:
    int id;
    Date date;
    std::string remark;

public:
    Record(int id, const Date& date, const std::string& remark);
    virtual ~Record();

    int getId() const { return id; }
    const Date& getDate() const { return date; }
    const std::string& getRemark() const { return remark; }

    void setId(int value) { id = value; }
    void setDate(const Date& value) { date = value; }
    void setRemark(const std::string& value) { remark = value; }

    virtual Money amount() const = 0;
    virtual std::string typeName() const = 0;
    virtual void display() const = 0;
    virtual std::string toCSV() const = 0;
};

#endif
