#include "WeddingBook.h"

#include <algorithm>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace {

std::string trim(const std::string& text) {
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

std::vector<std::string> split(const std::string& line, char delimiter) {
    std::vector<std::string> parts;
    std::string current;
    for (char ch : line) {
        if (ch == delimiter) {
            parts.push_back(current);
            current.clear();
        } else {
            current.push_back(ch);
        }
    }
    parts.push_back(current);
    return parts;
}

bool parseInt(const std::string& text, int& out) {
    std::string value = trim(text);
    if (value.empty()) return false;
    std::istringstream iss(value);
    int parsed = 0;
    char extra = 0;
    if (!(iss >> parsed) || (iss >> extra)) return false;
    out = parsed;
    return true;
}

bool parseBool(const std::string& text, bool& out) {
    std::string value = trim(text);
    if (value == "1" || value == "true" || value == "是") { out = true; return true; }
    if (value == "0" || value == "false" || value == "否") { out = false; return true; }
    return false;
}

std::string formatRate(double rate) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1) << rate << "%";
    return oss.str();
}

}  // namespace

WeddingBook::WeddingBook()
    : coupleName("未设置"),
      weddingDate(2026, 5, 20),
      place("未设置"),
      budget(0.0),
      nextId(1) {}

WeddingBook::~WeddingBook() {
    clearRecords();
}

void WeddingBook::clearRecords() {
    for (Record* record : records) {
        delete record;
    }
    records.clear();
}

void WeddingBook::updateNextId() {
    int maxId = 0;
    for (const Record* record : records) {
        if (record->getId() > maxId) maxId = record->getId();
    }
    nextId = maxId + 1;
}

void WeddingBook::setInfo(const std::string& couple,
                          const Date& date,
                          const std::string& location,
                          const Money& budgetMoney) {
    coupleName = couple.empty() ? "未设置" : couple;
    weddingDate = date;
    place = location.empty() ? "未设置" : location;
    budget = budgetMoney.isNegative() ? Money(0.0) : budgetMoney;
}

bool WeddingBook::addGift(const Date& date,
                          const std::string& guestName,
                          Relation relation,
                          const Money& giftMoney,
                          const std::string& giftDescription,
                          int tableNumber,
                          bool attended,
                          int companions,
                          const std::string& remark,
                          int* assignedId) {
    if (trim(guestName).empty()) return false;
    if (giftMoney.isNegative()) return false;
    if (tableNumber < 0 || companions < 0) return false;
    if (!date.valid()) return false;

    int id = nextId++;
    GiftRecord* record = new GiftRecord(id, date, trim(guestName), relation,
                                        giftMoney, giftDescription, tableNumber,
                                        attended, companions, remark);
    records.push_back(record);
    if (assignedId) *assignedId = id;
    return true;
}

bool WeddingBook::addExpense(const Date& date,
                             const std::string& item,
                             ExpenseCategory category,
                             const Money& expenseMoney,
                             const std::string& remark,
                             int* assignedId) {
    if (trim(item).empty()) return false;
    if (expenseMoney.isNegative()) return false;
    if (!date.valid()) return false;

    int id = nextId++;
    ExpenseRecord* record = new ExpenseRecord(id, date, trim(item), category,
                                              expenseMoney, remark);
    records.push_back(record);
    if (assignedId) *assignedId = id;
    return true;
}

bool WeddingBook::markReturn(int id,
                             const Money& money,
                             const std::string& description,
                             const Date& date) {
    if (money.isNegative() || !date.valid()) return false;
    Record* record = findById(id);
    if (!record) return false;
    GiftRecord* gift = dynamic_cast<GiftRecord*>(record);
    if (!gift || gift->isReturned()) return false;
    gift->markReturn(money, description, date);
    return true;
}

Record* WeddingBook::findById(int id) {
    for (Record* record : records) {
        if (record->getId() == id) return record;
    }
    return nullptr;
}

const Record* WeddingBook::findById(int id) const {
    for (const Record* record : records) {
        if (record->getId() == id) return record;
    }
    return nullptr;
}

std::vector<GiftRecord*> WeddingBook::queryByName(const std::string& keyword) const {
    std::vector<GiftRecord*> result;
    for (Record* record : records) {
        GiftRecord* gift = dynamic_cast<GiftRecord*>(record);
        if (gift && gift->getGuestName().find(keyword) != std::string::npos) {
            result.push_back(gift);
        }
    }
    return result;
}

std::vector<GiftRecord*> WeddingBook::queryByRelation(Relation relation) const {
    std::vector<GiftRecord*> result;
    for (Record* record : records) {
        GiftRecord* gift = dynamic_cast<GiftRecord*>(record);
        if (gift && gift->getRelation() == relation) result.push_back(gift);
    }
    return result;
}

std::vector<GiftRecord*> WeddingBook::queryByTable(int tableNumber) const {
    std::vector<GiftRecord*> result;
    for (Record* record : records) {
        GiftRecord* gift = dynamic_cast<GiftRecord*>(record);
        if (gift && gift->getTableNumber() == tableNumber) result.push_back(gift);
    }
    return result;
}

std::vector<Record*> WeddingBook::queryByAmount(const Money& minMoney,
                                                const Money& maxMoney) const {
    std::vector<Record*> result;
    for (Record* record : records) {
        Money value = record->amount();
        if (value >= minMoney && value <= maxMoney) result.push_back(record);
    }
    return result;
}

std::vector<Record*> WeddingBook::queryByDateRange(const Date& start,
                                                   const Date& end) const {
    std::vector<Record*> result;
    for (Record* record : records) {
        if (record->getDate() >= start && record->getDate() <= end) {
            result.push_back(record);
        }
    }
    return result;
}

std::vector<GiftRecord*> WeddingBook::rankByGiftMoney() const {
    std::vector<GiftRecord*> result = allGifts();
    std::sort(result.begin(), result.end(), [](const GiftRecord* a, const GiftRecord* b) {
        if (a->getGiftMoney() != b->getGiftMoney()) {
            return a->getGiftMoney() > b->getGiftMoney();
        }
        return a->getId() < b->getId();
    });
    return result;
}

std::vector<GiftRecord*> WeddingBook::pendingReturns() const {
    std::vector<GiftRecord*> result;
    for (Record* record : records) {
        GiftRecord* gift = dynamic_cast<GiftRecord*>(record);
        if (gift && !gift->isReturned()) result.push_back(gift);
    }
    return result;
}

std::vector<GiftRecord*> WeddingBook::allGifts() const {
    std::vector<GiftRecord*> result;
    for (Record* record : records) {
        GiftRecord* gift = dynamic_cast<GiftRecord*>(record);
        if (gift) result.push_back(gift);
    }
    return result;
}

std::vector<ExpenseRecord*> WeddingBook::allExpenses() const {
    std::vector<ExpenseRecord*> result;
    for (Record* record : records) {
        ExpenseRecord* expense = dynamic_cast<ExpenseRecord*>(record);
        if (expense) result.push_back(expense);
    }
    return result;
}

Statistics WeddingBook::statistics() const {
    Statistics stats;
    stats.totalGift = Money();
    stats.totalExpense = Money();
    stats.giftCount = 0;
    stats.expenseCount = 0;
    stats.returnedCount = 0;

    for (const Record* record : records) {
        if (const GiftRecord* gift = dynamic_cast<const GiftRecord*>(record)) {
            stats.totalGift += gift->getGiftMoney();
            ++stats.giftCount;
            if (gift->isReturned()) ++stats.returnedCount;
        } else if (const ExpenseRecord* expense = dynamic_cast<const ExpenseRecord*>(record)) {
            stats.totalExpense += expense->getExpenseMoney();
            ++stats.expenseCount;
        }
    }
    stats.netBalance = stats.totalGift - stats.totalExpense;
    stats.returnRate = stats.giftCount == 0
                           ? 0.0
                           : (static_cast<double>(stats.returnedCount) * 100.0 /
                              static_cast<double>(stats.giftCount));
    return stats;
}

int WeddingBook::giftCount() const {
    return statistics().giftCount;
}

int WeddingBook::expenseCount() const {
    return statistics().expenseCount;
}

std::string WeddingBook::generateReport() const {
    Statistics stats = statistics();
    std::ostringstream oss;
    oss << "============================================================\n";
    oss << "                    婚礼记账册 报表\n";
    oss << "============================================================\n";
    oss << "新人姓名: " << coupleName << "\n";
    oss << "婚礼日期: " << weddingDate << "\n";
    oss << "婚礼地点: " << place << "\n";
    oss << "预算金额: " << budget << "\n";
    oss << "------------------------------------------------------------\n";
    oss << "统计摘要\n";
    oss << "总礼金: " << stats.totalGift << "\n";
    oss << "总支出: " << stats.totalExpense << "\n";
    oss << "净结余: " << stats.netBalance << "\n";
    oss << "回礼完成率: " << formatRate(stats.returnRate)
        << " (" << stats.returnedCount << "/" << stats.giftCount << ")\n";
    oss << "礼金记录: " << stats.giftCount << " 条\n";
    oss << "支出记录: " << stats.expenseCount << " 条\n";
    oss << "------------------------------------------------------------\n";
    oss << "礼金明细\n";
    std::vector<GiftRecord*> gifts = allGifts();
    if (gifts.empty()) {
        oss << "（无礼金记录）\n";
    } else {
        for (const GiftRecord* gift : gifts) {
            oss << "[" << gift->getId() << "] " << gift->getDate()
                << " | " << gift->getGuestName()
                << " | " << relationToString(gift->getRelation())
                << " | " << gift->getGiftMoney()
                << " | 桌号:" << gift->getTableNumber()
                << " | 到场:" << (gift->isAttended() ? "是" : "否")
                << " | 随行:" << gift->getCompanions()
                << " | 礼品:" << (gift->getGiftDescription().empty() ? "-" : gift->getGiftDescription())
                << " | 回礼:" << (gift->isReturned() ? gift->getReturnMoney().toString() : "待回礼")
                << " | 备注:" << (gift->getRemark().empty() ? "-" : gift->getRemark()) << "\n";
        }
    }
    oss << "------------------------------------------------------------\n";
    oss << "支出明细\n";
    std::vector<ExpenseRecord*> expenses = allExpenses();
    if (expenses.empty()) {
        oss << "（无支出记录）\n";
    } else {
        for (const ExpenseRecord* expense : expenses) {
            oss << "[" << expense->getId() << "] " << expense->getDate()
                << " | " << expense->getItem()
                << " | " << expenseCategoryToString(expense->getCategory())
                << " | " << expense->getExpenseMoney()
                << " | 备注:" << (expense->getRemark().empty() ? "-" : expense->getRemark()) << "\n";
        }
    }
    oss << "------------------------------------------------------------\n";
    oss << "待回礼名单\n";
    std::vector<GiftRecord*> pending = pendingReturns();
    if (pending.empty()) {
        oss << "（无待回礼记录）\n";
    } else {
        for (const GiftRecord* gift : pending) {
            oss << "[" << gift->getId() << "] " << gift->getGuestName()
                << " | 礼金:" << gift->getGiftMoney()
                << " | 桌号:" << gift->getTableNumber() << "\n";
        }
    }
    oss << "============================================================\n";
    return oss.str();
}

bool WeddingBook::saveToFile(const std::string& infoPath,
                             const std::string& recordsPath) const {
    std::ofstream infoOut(infoPath.c_str(), std::ios::out | std::ios::trunc);
    if (!infoOut) return false;
    infoOut << coupleName << "|" << weddingDate.toString() << "|"
            << place << "|" << budget.toString() << "\n";
    infoOut.close();
    if (!infoOut) return false;

    std::ofstream recordsOut(recordsPath.c_str(), std::ios::out | std::ios::trunc);
    if (!recordsOut) return false;
    for (const Record* record : records) {
        recordsOut << record->toCSV() << "\n";
    }
    recordsOut.close();
    return static_cast<bool>(recordsOut);
}

bool WeddingBook::loadFromFile(const std::string& infoPath,
                               const std::string& recordsPath) {
    clearRecords();
    nextId = 1;

    std::ifstream infoIn(infoPath.c_str());
    if (infoIn) {
        std::string line;
        if (std::getline(infoIn, line)) {
            std::vector<std::string> fields = split(line, '|');
            if (fields.size() >= 4) {
                std::string couple = trim(fields[0]);
                Date date(trim(fields[1]));
                std::string location = trim(fields[2]);
                bool moneyOk = false;
                Money budgetMoney = Money::fromString(fields[3], &moneyOk);
                if (!couple.empty() && date.valid() && moneyOk && !budgetMoney.isNegative()) {
                    coupleName = couple;
                    weddingDate = date;
                    place = location.empty() ? "未设置" : location;
                    budget = budgetMoney;
                }
            }
        }
    }

    std::ifstream recordsIn(recordsPath.c_str());
    if (!recordsIn) return true;

    std::string line;
    int lineNumber = 0;
    while (std::getline(recordsIn, line)) {
        ++lineNumber;
        if (trim(line).empty()) continue;
        std::vector<std::string> fields = split(line, ',');
        if (fields.empty()) continue;
        std::string type = trim(fields[0]);

        if (type == "G") {
            if (fields.size() < 15) {
                std::cerr << "records.csv 第 " << lineNumber << " 行格式错误，已跳过。\n";
                continue;
            }
            int id = 0, tableNumber = 0, companions = 0;
            bool attended = false, returned = false;
            Date date(trim(fields[2]));
            Relation relation = Relation::Other;
            bool moneyOk = false;
            Money giftMoney = Money::fromString(fields[5], &moneyOk);
            bool returnMoneyOk = true;
            Money returnMoney = Money::fromString(fields[11], &returnMoneyOk);
            Date returnDate(trim(fields[13]));

            bool valid = parseInt(fields[1], id) && id > 0 && date.valid() &&
                         !trim(fields[3]).empty() &&
                         relationFromString(trim(fields[4]), relation) &&
                         moneyOk && !giftMoney.isNegative() &&
                         parseInt(fields[7], tableNumber) && tableNumber >= 0 &&
                         parseBool(fields[8], attended) &&
                         parseInt(fields[9], companions) && companions >= 0 &&
                         parseBool(fields[10], returned);
            if (valid && returned) {
                valid = returnMoneyOk && !returnMoney.isNegative() && returnDate.valid();
            }
            if (!valid) {
                std::cerr << "records.csv 第 " << lineNumber << " 行格式错误，已跳过。\n";
                continue;
            }
            GiftRecord* gift = new GiftRecord(id, date, trim(fields[3]), relation,
                                              giftMoney, fields[6], tableNumber,
                                              attended, companions, fields[14]);
            if (returned) {
                gift->restoreReturnState(true, returnMoney, fields[12], returnDate);
            }
            records.push_back(gift);
        } else if (type == "E") {
            if (fields.size() < 7) {
                std::cerr << "records.csv 第 " << lineNumber << " 行格式错误，已跳过。\n";
                continue;
            }
            int id = 0;
            Date date(trim(fields[2]));
            ExpenseCategory category = ExpenseCategory::Other;
            bool moneyOk = false;
            Money expenseMoney = Money::fromString(fields[5], &moneyOk);
            bool valid = parseInt(fields[1], id) && id > 0 && date.valid() &&
                         !trim(fields[3]).empty() &&
                         expenseCategoryFromString(trim(fields[4]), category) &&
                         moneyOk && !expenseMoney.isNegative();
            if (!valid) {
                std::cerr << "records.csv 第 " << lineNumber << " 行格式错误，已跳过。\n";
                continue;
            }
            records.push_back(new ExpenseRecord(id, date, trim(fields[3]), category,
                                                expenseMoney, fields[6]));
        } else {
            std::cerr << "records.csv 第 " << lineNumber << " 行格式错误，已跳过。\n";
        }
    }
    updateNextId();
    return true;
}
