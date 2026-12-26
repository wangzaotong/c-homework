#include "ExpenseRecord.h"

#include <sstream>

ExpenseRecord::ExpenseRecord(int idValue,
                             const Date& dateValue,
                             const std::string& itemValue,
                             ExpenseCategory categoryValue,
                             const Money& expenseMoneyValue,
                             const std::string& remarkValue)
    : Record(idValue, dateValue, remarkValue),
      item(itemValue),
      category(categoryValue),
      expenseMoney(expenseMoneyValue) {}

void ExpenseRecord::display() const {
    std::cout << "[" << id << "] " << date << "  " << item
              << " (" << expenseCategoryToString(category) << ")  " << expenseMoney
              << "  备注:" << (remark.empty() ? "-" : remark) << "\n";
}

std::string ExpenseRecord::toCSV() const {
    std::ostringstream oss;
    oss << "E," << id << "," << date.toString() << "," << item << ","
        << expenseCategoryToString(category) << "," << expenseMoney.toString() << ","
        << remark;
    return oss.str();
}
