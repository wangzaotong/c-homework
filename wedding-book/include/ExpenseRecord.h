#ifndef WEDDING_EXPENSE_RECORD_H
#define WEDDING_EXPENSE_RECORD_H

#include "Record.h"

class ExpenseRecord : public Record {
private:
    std::string item;
    ExpenseCategory category;
    Money expenseMoney;

public:
    ExpenseRecord(int id,
                  const Date& date,
                  const std::string& item,
                  ExpenseCategory category,
                  const Money& expenseMoney,
                  const std::string& remark);

    Money amount() const override { return expenseMoney; }
    std::string typeName() const override { return "支出"; }
    void display() const override;
    std::string toCSV() const override;

    const std::string& getItem() const { return item; }
    ExpenseCategory getCategory() const { return category; }
    const Money& getExpenseMoney() const { return expenseMoney; }

    void setItem(const std::string& value) { item = value; }
    void setCategory(ExpenseCategory value) { category = value; }
    void setExpenseMoney(const Money& value) { expenseMoney = value; }
};

#endif
