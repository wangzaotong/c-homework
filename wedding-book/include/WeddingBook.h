#ifndef WEDDING_BOOK_H
#define WEDDING_BOOK_H

#include <string>
#include <vector>
#include "Record.h"
#include "GiftRecord.h"
#include "ExpenseRecord.h"

struct Statistics {
    Money totalGift;
    Money totalExpense;
    Money netBalance;
    double returnRate;
    int giftCount;
    int expenseCount;
    int returnedCount;
};

class WeddingBook {
private:
    std::string coupleName;
    Date weddingDate;
    std::string place;
    Money budget;
    std::vector<Record*> records;
    int nextId;

    void clearRecords();
    void updateNextId();

public:
    WeddingBook();
    ~WeddingBook();
    WeddingBook(const WeddingBook&) = delete;
    WeddingBook& operator=(const WeddingBook&) = delete;

    void setInfo(const std::string& couple,
                 const Date& date,
                 const std::string& location,
                 const Money& budgetMoney);
    const std::string& getCoupleName() const { return coupleName; }
    const Date& getWeddingDate() const { return weddingDate; }
    const std::string& getPlace() const { return place; }
    const Money& getBudget() const { return budget; }

    bool addGift(const Date& date,
                 const std::string& guestName,
                 Relation relation,
                 const Money& giftMoney,
                 const std::string& giftDescription,
                 int tableNumber,
                 bool attended,
                 int companions,
                 const std::string& remark,
                 int* assignedId = nullptr);
    bool addExpense(const Date& date,
                    const std::string& item,
                    ExpenseCategory category,
                    const Money& expenseMoney,
                    const std::string& remark,
                    int* assignedId = nullptr);
    bool markReturn(int id,
                    const Money& money,
                    const std::string& description,
                    const Date& date);
    Record* findById(int id);
    const Record* findById(int id) const;

    std::vector<GiftRecord*> queryByName(const std::string& keyword) const;
    std::vector<GiftRecord*> queryByRelation(Relation relation) const;
    std::vector<GiftRecord*> queryByTable(int tableNumber) const;
    std::vector<Record*> queryByAmount(const Money& minMoney, const Money& maxMoney) const;
    std::vector<Record*> queryByDateRange(const Date& start, const Date& end) const;
    std::vector<GiftRecord*> rankByGiftMoney() const;
    std::vector<GiftRecord*> pendingReturns() const;

    std::vector<GiftRecord*> allGifts() const;
    std::vector<ExpenseRecord*> allExpenses() const;
    const std::vector<Record*>& allRecords() const { return records; }

    Statistics statistics() const;
    int giftCount() const;
    int expenseCount() const;
    std::string generateReport() const;

    bool saveToFile(const std::string& infoPath, const std::string& recordsPath) const;
    bool loadFromFile(const std::string& infoPath, const std::string& recordsPath);
};

#endif
