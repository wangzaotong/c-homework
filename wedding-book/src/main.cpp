#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

#include "ConsoleUI.h"
#include "Date.h"
#include "ExpenseRecord.h"
#include "GiftRecord.h"
#include "Money.h"
#include "Record.h"
#include "WeddingBook.h"

namespace {

const std::string INFO_FILE = "data/wedding_info.txt";
const std::string RECORDS_FILE = "data/records.csv";
const std::string REPORT_FILE = "report.txt";

std::string trimText(const std::string& text) {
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

bool readInt(const std::string& text, int& value) {
    std::string input = trimText(text);
    if (input.empty()) return false;
    std::istringstream iss(input);
    int parsed = 0;
    char extra = 0;
    if (!(iss >> parsed) || (iss >> extra)) return false;
    value = parsed;
    return true;
}

bool readMoney(const std::string& text, Money& value) {
    bool ok = false;
    Money parsed = Money::fromString(text, &ok);
    if (!ok) return false;
    value = parsed;
    return true;
}

bool readDate(const std::string& text, Date& value) {
    Date parsed(trimText(text));
    if (!parsed.valid()) return false;
    value = parsed;
    return true;
}

std::string formatRate(double rate) {
    std::ostringstream oss;
    oss.setf(std::ios::fixed);
    oss.precision(1);
    oss << rate << "%";
    return oss.str();
}

void showSplash() {
    ConsoleUI::clearScreen();
    ConsoleUI::setColor(ConsoleUI::Magenta);
    std::cout << "┌──────────────────────────────────────────────────────────────────────┐\n";
    std::cout << "│                         🎊  婚礼记账册  v1.0                          │\n";
    std::cout << "│                                                                      │\n";
    std::cout << "│              礼金 · 支出 · 回礼 一体化管理系统（字符画版）            │\n";
    std::cout << "└──────────────────────────────────────────────────────────────────────┘\n";
    ConsoleUI::resetColor();
    ConsoleUI::pause();
}

void showStatisticsCards(const WeddingBook& book) {
    Statistics stats = book.statistics();
    ConsoleUI::setColor(ConsoleUI::Cyan);
    std::cout << "┌──────────────────────────────────────────────────────────────────────┐\n";
    std::cout << "│ 总礼金: " << ConsoleUI::padRight(stats.totalGift.toString(), 14)
              << " 总支出: " << ConsoleUI::padRight(stats.totalExpense.toString(), 14)
              << " 净结余: " << ConsoleUI::padRight(stats.netBalance.toString(), 14) << " │\n";
    std::cout << "│ 回礼完成率: " << ConsoleUI::padRight(formatRate(stats.returnRate), 10)
              << " 礼金记录: " << ConsoleUI::padRight(std::to_string(stats.giftCount) + " 条", 10)
              << " 支出记录: " << ConsoleUI::padRight(std::to_string(stats.expenseCount) + " 条", 10) << " │\n";
    std::cout << "└──────────────────────────────────────────────────────────────────────┘\n";
    ConsoleUI::resetColor();
}

void showGiftTable(const std::vector<GiftRecord*>& gifts) {
    if (gifts.empty()) {
        ConsoleUI::err("没有匹配记录");
        return;
    }
    std::vector<std::vector<std::string>> rows;
    for (const GiftRecord* gift : gifts) {
        rows.push_back({
            std::to_string(gift->getId()),
            gift->getDate().toString(),
            gift->getGuestName(),
            relationToString(gift->getRelation()),
            gift->getGiftMoney().toString(),
            std::to_string(gift->getTableNumber()),
            gift->isAttended() ? "是" : "否",
            gift->isReturned() ? gift->getReturnMoney().toString() : "待回礼"
        });
    }
    ConsoleUI::drawTable({"编号", "日期", "姓名", "关系", "礼金", "桌号", "到场", "回礼"},
                         rows, {4, 10, 10, 6, 10, 4, 4, 10});
}

void showExpenseTable(const std::vector<ExpenseRecord*>& expenses) {
    if (expenses.empty()) {
        ConsoleUI::err("没有匹配记录");
        return;
    }
    std::vector<std::vector<std::string>> rows;
    for (const ExpenseRecord* expense : expenses) {
        rows.push_back({
            std::to_string(expense->getId()),
            expense->getDate().toString(),
            expense->getItem(),
            expenseCategoryToString(expense->getCategory()),
            expense->getExpenseMoney().toString(),
            expense->getRemark().empty() ? "-" : expense->getRemark()
        });
    }
    ConsoleUI::drawTable({"编号", "日期", "项目", "类别", "金额", "备注"},
                         rows, {4, 10, 14, 6, 10, 16});
}

void showRecordTable(const std::vector<Record*>& records) {
    if (records.empty()) {
        ConsoleUI::err("没有匹配记录");
        return;
    }
    std::vector<std::vector<std::string>> rows;
    for (const Record* record : records) {
        rows.push_back({
            std::to_string(record->getId()),
            record->getDate().toString(),
            record->typeName(),
            record->amount().toString(),
            record->getRemark().empty() ? "-" : record->getRemark()
        });
    }
    ConsoleUI::drawTable({"编号", "日期", "类型", "金额", "备注"},
                         rows, {4, 10, 6, 10, 24});
}

void pageInfo(WeddingBook& book) {
    while (true) {
        ConsoleUI::clearScreen();
        ConsoleUI::drawTitleBar("账册信息管理", "输入 0 返回主菜单");
        ConsoleUI::drawContentLine("  新人姓名: " + book.getCoupleName(), ConsoleUI::Cyan);
        ConsoleUI::drawContentLine("  婚礼日期: " + book.getWeddingDate().toString(), ConsoleUI::Cyan);
        ConsoleUI::drawContentLine("  婚礼地点: " + book.getPlace(), ConsoleUI::Cyan);
        ConsoleUI::drawContentLine("  预算金额: " + book.getBudget().toString(), ConsoleUI::Cyan);
        ConsoleUI::drawSeparator();
        ConsoleUI::drawContentLine("  [1] 修改新人姓名", ConsoleUI::Yellow);
        ConsoleUI::drawContentLine("  [2] 修改婚礼日期", ConsoleUI::Yellow);
        ConsoleUI::drawContentLine("  [3] 修改婚礼地点", ConsoleUI::Yellow);
        ConsoleUI::drawContentLine("  [4] 修改预算金额", ConsoleUI::Yellow);
        ConsoleUI::drawContentLine("  [0] 返回主菜单", ConsoleUI::Yellow);
        ConsoleUI::drawBottom();

        std::string choiceText = ConsoleUI::inputField("请选择", "0");
        int choice = 0;
        if (!readInt(choiceText, choice)) {
            ConsoleUI::err("无效输入");
            ConsoleUI::pause();
            continue;
        }
        if (choice == 0) return;

        std::string couple = book.getCoupleName();
        Date date = book.getWeddingDate();
        std::string place = book.getPlace();
        Money budget = book.getBudget();

        if (choice == 1) {
            std::string value = ConsoleUI::inputField("新人姓名", couple);
            if (trimText(value).empty()) {
                ConsoleUI::err("姓名不能为空");
                ConsoleUI::pause();
                continue;
            }
            couple = trimText(value);
        } else if (choice == 2) {
            std::string value = ConsoleUI::inputField("婚礼日期(YYYY-MM-DD)", date.toString());
            if (!readDate(value, date)) {
                ConsoleUI::err("日期非法");
                ConsoleUI::pause();
                continue;
            }
        } else if (choice == 3) {
            std::string value = ConsoleUI::inputField("婚礼地点", place);
            if (trimText(value).empty()) {
                ConsoleUI::err("地点不能为空");
                ConsoleUI::pause();
                continue;
            }
            place = trimText(value);
        } else if (choice == 4) {
            std::string value = ConsoleUI::inputField("预算金额", budget.toString());
            if (!readMoney(value, budget) || budget.isNegative()) {
                ConsoleUI::err("预算金额不能为负");
                ConsoleUI::pause();
                continue;
            }
        } else {
            ConsoleUI::err("无效选项");
            ConsoleUI::pause();
            continue;
        }

        book.setInfo(couple, date, place, budget);
        ConsoleUI::ok("账册信息已更新");
        std::string saveChoice = ConsoleUI::inputField("是否立即保存到文件？(y/n)", "y");
        if (saveChoice == "y" || saveChoice == "Y") {
            if (book.saveToFile(INFO_FILE, RECORDS_FILE)) {
                ConsoleUI::ok("已保存到 " + INFO_FILE + " 和 " + RECORDS_FILE);
            } else {
                ConsoleUI::err("保存失败，请检查 data 目录是否存在");
            }
        }
        ConsoleUI::pause();
    }
}

void pageGift(WeddingBook& book) {
    ConsoleUI::clearScreen();
    ConsoleUI::drawTitleBar("礼金登记", "输入 0 返回主菜单");
    showGiftTable(book.allGifts());
    ConsoleUI::drawSeparator();

    std::string dateText = ConsoleUI::inputField("日期(YYYY-MM-DD)", book.getWeddingDate().toString());
    Date date;
    if (!readDate(dateText, date)) {
        ConsoleUI::err("日期非法");
        ConsoleUI::pause();
        return;
    }

    std::string guestName = trimText(ConsoleUI::inputField("宾客姓名", ""));
    if (guestName.empty()) {
        ConsoleUI::err("姓名不能为空");
        ConsoleUI::pause();
        return;
    }

    ConsoleUI::drawContentLine("  关系: 1.亲属 2.朋友 3.同事 4.同学 5.邻居 6.其他", ConsoleUI::Yellow);
    int relationChoice = 1;
    if (!readInt(ConsoleUI::inputField("关系编号", "1"), relationChoice) ||
        relationChoice < 1 || relationChoice > 6) {
        ConsoleUI::err("无效的关系编号");
        ConsoleUI::pause();
        return;
    }
    Relation relation = static_cast<Relation>(relationChoice - 1);

    Money giftMoney;
    if (!readMoney(ConsoleUI::inputField("礼金金额", "0"), giftMoney) || giftMoney.isNegative()) {
        ConsoleUI::err("金额不能为负");
        ConsoleUI::pause();
        return;
    }

    std::string giftDescription = ConsoleUI::inputField("礼品描述", "无");
    int tableNumber = 0;
    if (!readInt(ConsoleUI::inputField("桌号", "0"), tableNumber) || tableNumber < 0) {
        ConsoleUI::err("桌号不能为负");
        ConsoleUI::pause();
        return;
    }

    std::string attendedText = ConsoleUI::inputField("是否到场(y/n)", "y");
    bool attended = (attendedText == "y" || attendedText == "Y" || attendedText == "是");

    int companions = 0;
    if (!readInt(ConsoleUI::inputField("随行人数", "0"), companions) || companions < 0) {
        ConsoleUI::err("随行人数不能为负");
        ConsoleUI::pause();
        return;
    }

    std::string remark = ConsoleUI::inputField("备注", "");

    ConsoleUI::drawSeparator();
    ConsoleUI::drawContentLine("  确认摘要: " + guestName + " | " + date.toString() + " | " +
                               relationToString(relation) + " | " + giftMoney.toString() +
                               " | 桌号 " + std::to_string(tableNumber), ConsoleUI::Cyan);
    std::string confirm = ConsoleUI::inputField("确认提交？(y/n)", "y");
    if (confirm != "y" && confirm != "Y") {
        ConsoleUI::err("已取消登记");
        ConsoleUI::pause();
        return;
    }

    int assignedId = 0;
    if (book.addGift(date, guestName, relation, giftMoney, giftDescription,
                     tableNumber, attended, companions, remark, &assignedId)) {
        ConsoleUI::ok("礼金记录已登记，编号: " + std::to_string(assignedId));
    } else {
        ConsoleUI::err("礼金登记失败，请检查输入");
    }
    ConsoleUI::pause();
}

void pageExpense(WeddingBook& book) {
    ConsoleUI::clearScreen();
    ConsoleUI::drawTitleBar("支出登记", "输入 0 返回主菜单");
    showExpenseTable(book.allExpenses());
    ConsoleUI::drawSeparator();

    std::string dateText = ConsoleUI::inputField("日期(YYYY-MM-DD)", book.getWeddingDate().toString());
    Date date;
    if (!readDate(dateText, date)) {
        ConsoleUI::err("日期非法");
        ConsoleUI::pause();
        return;
    }

    std::string item = trimText(ConsoleUI::inputField("支出项目", ""));
    if (item.empty()) {
        ConsoleUI::err("项目名称不能为空");
        ConsoleUI::pause();
        return;
    }

    ConsoleUI::drawContentLine("  类别: 1.场地 2.餐饮 3.婚庆 4.服装 5.交通 6.其他", ConsoleUI::Yellow);
    int categoryChoice = 1;
    if (!readInt(ConsoleUI::inputField("类别编号", "1"), categoryChoice) ||
        categoryChoice < 1 || categoryChoice > 6) {
        ConsoleUI::err("无效的类别编号");
        ConsoleUI::pause();
        return;
    }
    ExpenseCategory category = static_cast<ExpenseCategory>(categoryChoice - 1);

    Money expenseMoney;
    if (!readMoney(ConsoleUI::inputField("支出金额", "0"), expenseMoney) || expenseMoney.isNegative()) {
        ConsoleUI::err("金额不能为负");
        ConsoleUI::pause();
        return;
    }

    std::string remark = ConsoleUI::inputField("备注", "");

    ConsoleUI::drawSeparator();
    ConsoleUI::drawContentLine("  确认摘要: " + item + " | " + date.toString() + " | " +
                               expenseCategoryToString(category) + " | " + expenseMoney.toString(),
                               ConsoleUI::Cyan);
    std::string confirm = ConsoleUI::inputField("确认提交？(y/n)", "y");
    if (confirm != "y" && confirm != "Y") {
        ConsoleUI::err("已取消登记");
        ConsoleUI::pause();
        return;
    }

    int assignedId = 0;
    if (book.addExpense(date, item, category, expenseMoney, remark, &assignedId)) {
        ConsoleUI::ok("支出记录已登记，编号: " + std::to_string(assignedId));
        Statistics stats = book.statistics();
        if (stats.totalExpense > book.getBudget()) {
            ConsoleUI::err("警告：累计支出 " + stats.totalExpense.toString() +
                           " 已超过预算 " + book.getBudget().toString());
        }
    } else {
        ConsoleUI::err("支出登记失败，请检查输入");
    }
    ConsoleUI::pause();
}

void pageReturn(WeddingBook& book) {
    while (true) {
        ConsoleUI::clearScreen();
        ConsoleUI::drawTitleBar("回礼管理", "输入 0 返回主菜单");
        showGiftTable(book.allGifts());
        ConsoleUI::drawSeparator();
        ConsoleUI::drawContentLine("  [1] 登记回礼", ConsoleUI::Yellow);
        ConsoleUI::drawContentLine("  [2] 查看待回礼名单", ConsoleUI::Yellow);
        ConsoleUI::drawContentLine("  [0] 返回主菜单", ConsoleUI::Yellow);
        ConsoleUI::drawBottom();

        int choice = 0;
        if (!readInt(ConsoleUI::inputField("请选择", "0"), choice)) {
            ConsoleUI::err("无效输入");
            ConsoleUI::pause();
            continue;
        }
        if (choice == 0) return;
        if (choice == 2) {
            showGiftTable(book.pendingReturns());
            ConsoleUI::pause();
            continue;
        }
        if (choice != 1) {
            ConsoleUI::err("无效选项");
            ConsoleUI::pause();
            continue;
        }

        int id = 0;
        if (!readInt(ConsoleUI::inputField("礼金记录编号", ""), id)) {
            ConsoleUI::err("无效输入");
            ConsoleUI::pause();
            continue;
        }
        Record* record = book.findById(id);
        if (!record) {
            ConsoleUI::err("未找到该记录");
            ConsoleUI::pause();
            continue;
        }
        GiftRecord* gift = dynamic_cast<GiftRecord*>(record);
        if (!gift) {
            ConsoleUI::err("该编号不是礼金记录");
            ConsoleUI::pause();
            continue;
        }
        if (gift->isReturned()) {
            ConsoleUI::err("该记录已登记回礼");
            ConsoleUI::pause();
            continue;
        }

        Money returnMoney;
        if (!readMoney(ConsoleUI::inputField("回礼金额", "0"), returnMoney) || returnMoney.isNegative()) {
            ConsoleUI::err("金额不能为负");
            ConsoleUI::pause();
            continue;
        }
        std::string description = ConsoleUI::inputField("回礼礼品描述", "无");
        Date returnDate;
        if (!readDate(ConsoleUI::inputField("回礼日期(YYYY-MM-DD)", book.getWeddingDate().toString()),
                      returnDate)) {
            ConsoleUI::err("日期非法");
            ConsoleUI::pause();
            continue;
        }

        if (book.markReturn(id, returnMoney, description, returnDate)) {
            ConsoleUI::ok("回礼登记成功");
        } else {
            ConsoleUI::err("回礼登记失败");
        }
        ConsoleUI::pause();
    }
}

void pageQuery(WeddingBook& book) {
    while (true) {
        ConsoleUI::clearScreen();
        ConsoleUI::drawTitleBar("查册与统计", "输入 0 返回主菜单");
        showStatisticsCards(book);
        ConsoleUI::drawSeparator();
        ConsoleUI::drawContentLine("  [1] 按宾客姓名查询", ConsoleUI::Yellow);
        ConsoleUI::drawContentLine("  [2] 按关系查询", ConsoleUI::Yellow);
        ConsoleUI::drawContentLine("  [3] 按桌号查询", ConsoleUI::Yellow);
        ConsoleUI::drawContentLine("  [4] 按金额区间查询", ConsoleUI::Yellow);
        ConsoleUI::drawContentLine("  [5] 按日期范围查询", ConsoleUI::Yellow);
        ConsoleUI::drawContentLine("  [6] 礼金排行榜", ConsoleUI::Yellow);
        ConsoleUI::drawContentLine("  [7] 待回礼名单", ConsoleUI::Yellow);
        ConsoleUI::drawContentLine("  [0] 返回主菜单", ConsoleUI::Yellow);
        ConsoleUI::drawBottom();

        int choice = 0;
        if (!readInt(ConsoleUI::inputField("请选择", "0"), choice)) {
            ConsoleUI::err("无效输入");
            ConsoleUI::pause();
            continue;
        }
        if (choice == 0) return;

        if (choice == 1) {
            std::string keyword = trimText(ConsoleUI::inputField("姓名关键词", ""));
            showGiftTable(book.queryByName(keyword));
        } else if (choice == 2) {
            ConsoleUI::drawContentLine("  关系: 1.亲属 2.朋友 3.同事 4.同学 5.邻居 6.其他", ConsoleUI::Yellow);
            int relationChoice = 1;
            if (!readInt(ConsoleUI::inputField("关系编号", "1"), relationChoice) ||
                relationChoice < 1 || relationChoice > 6) {
                ConsoleUI::err("无效的关系编号");
                ConsoleUI::pause();
                continue;
            }
            showGiftTable(book.queryByRelation(static_cast<Relation>(relationChoice - 1)));
        } else if (choice == 3) {
            int tableNumber = 0;
            if (!readInt(ConsoleUI::inputField("桌号", "0"), tableNumber) || tableNumber < 0) {
                ConsoleUI::err("桌号不能为负");
                ConsoleUI::pause();
                continue;
            }
            showGiftTable(book.queryByTable(tableNumber));
        } else if (choice == 4) {
            Money minMoney, maxMoney;
            if (!readMoney(ConsoleUI::inputField("最小金额", "0"), minMoney) ||
                !readMoney(ConsoleUI::inputField("最大金额", "0"), maxMoney) ||
                minMoney.isNegative() || maxMoney.isNegative() || maxMoney < minMoney) {
                ConsoleUI::err("金额区间非法");
                ConsoleUI::pause();
                continue;
            }
            showRecordTable(book.queryByAmount(minMoney, maxMoney));
        } else if (choice == 5) {
            Date start, end;
            if (!readDate(ConsoleUI::inputField("起始日期(YYYY-MM-DD)", book.getWeddingDate().toString()), start) ||
                !readDate(ConsoleUI::inputField("结束日期(YYYY-MM-DD)", book.getWeddingDate().toString()), end) ||
                end < start) {
                ConsoleUI::err("日期范围非法");
                ConsoleUI::pause();
                continue;
            }
            showRecordTable(book.queryByDateRange(start, end));
        } else if (choice == 6) {
            showGiftTable(book.rankByGiftMoney());
        } else if (choice == 7) {
            showGiftTable(book.pendingReturns());
        } else {
            ConsoleUI::err("无效选项");
        }
        ConsoleUI::pause();
    }
}

void pageReport(WeddingBook& book) {
    ConsoleUI::clearScreen();
    ConsoleUI::drawTitleBar("报表导出", "输入 0 返回主菜单");
    std::string report = book.generateReport();
    std::istringstream iss(report);
    std::string line;
    while (std::getline(iss, line)) {
        ConsoleUI::drawContentLine(line, ConsoleUI::Cyan);
    }
    ConsoleUI::drawBottom();

    std::string choice = ConsoleUI::inputField("是否写入 report.txt？(y/n)", "y");
    if (choice == "y" || choice == "Y") {
        std::ofstream out(REPORT_FILE.c_str(), std::ios::out | std::ios::trunc);
        if (out) {
            out << report;
            out.close();
            if (out) {
                ConsoleUI::ok("报表已写入 " + REPORT_FILE);
            } else {
                ConsoleUI::err("报表写入失败");
            }
        } else {
            ConsoleUI::err("无法打开 " + REPORT_FILE);
        }
    }
    ConsoleUI::pause();
}

void pageSaveLoad(WeddingBook& book) {
    while (true) {
        ConsoleUI::clearScreen();
        ConsoleUI::drawTitleBar("保存 / 加载账册", "输入 0 返回主菜单");
        ConsoleUI::drawContentLine("  [1] 保存当前账册到文件", ConsoleUI::Yellow);
        ConsoleUI::drawContentLine("  [2] 从文件加载账册（将覆盖当前内存数据）", ConsoleUI::Yellow);
        ConsoleUI::drawContentLine("  [0] 返回主菜单", ConsoleUI::Yellow);
        ConsoleUI::drawBottom();

        int choice = 0;
        if (!readInt(ConsoleUI::inputField("请选择", "0"), choice)) {
            ConsoleUI::err("无效输入");
            ConsoleUI::pause();
            continue;
        }
        if (choice == 0) return;
        if (choice == 1) {
            if (book.saveToFile(INFO_FILE, RECORDS_FILE)) {
                ConsoleUI::ok("已保存到 " + INFO_FILE + " 和 " + RECORDS_FILE);
            } else {
                ConsoleUI::err("保存失败，请检查 data 目录是否存在");
            }
        } else if (choice == 2) {
            if (book.loadFromFile(INFO_FILE, RECORDS_FILE)) {
                ConsoleUI::ok("已从文件加载账册");
            } else {
                ConsoleUI::err("加载失败");
            }
        } else {
            ConsoleUI::err("无效选项");
        }
        ConsoleUI::pause();
    }
}

void showMainMenu(WeddingBook& book) {
    while (true) {
        ConsoleUI::clearScreen();
        ConsoleUI::drawTitleBar("🎊  婚礼记账册  v1.0");
        ConsoleUI::drawContentLine("  新人: " + book.getCoupleName() +
                                   "    日期: " + book.getWeddingDate().toString() +
                                   "    地点: " + book.getPlace(), ConsoleUI::Cyan);
        ConsoleUI::drawSeparator();
        ConsoleUI::drawContentLine("", ConsoleUI::Default);
        ConsoleUI::drawContentLine("      [1]  账册信息管理", ConsoleUI::Yellow);
        ConsoleUI::drawContentLine("      [2]  礼金登记", ConsoleUI::Yellow);
        ConsoleUI::drawContentLine("      [3]  支出登记", ConsoleUI::Yellow);
        ConsoleUI::drawContentLine("      [4]  回礼管理", ConsoleUI::Yellow);
        ConsoleUI::drawContentLine("      [5]  查册与统计", ConsoleUI::Yellow);
        ConsoleUI::drawContentLine("      [6]  报表导出", ConsoleUI::Yellow);
        ConsoleUI::drawContentLine("      [7]  保存 / 加载账册", ConsoleUI::Yellow);
        ConsoleUI::drawContentLine("      [0]  退出系统", ConsoleUI::Yellow);
        ConsoleUI::drawContentLine("", ConsoleUI::Default);
        ConsoleUI::drawSeparator();
        showStatisticsCards(book);
        ConsoleUI::drawBottom();

        int choice = 0;
        if (!readInt(ConsoleUI::inputField("请选择", "0"), choice)) {
            ConsoleUI::err("无效输入");
            ConsoleUI::pause();
            continue;
        }
        switch (choice) {
            case 0:
                if (book.saveToFile(INFO_FILE, RECORDS_FILE)) {
                    ConsoleUI::ok("退出前已自动保存账册");
                } else {
                    ConsoleUI::err("退出前自动保存失败");
                }
                return;
            case 1: pageInfo(book); break;
            case 2: pageGift(book); break;
            case 3: pageExpense(book); break;
            case 4: pageReturn(book); break;
            case 5: pageQuery(book); break;
            case 6: pageReport(book); break;
            case 7: pageSaveLoad(book); break;
            default:
                ConsoleUI::err("无效选项");
                ConsoleUI::pause();
                break;
        }
    }
}

}  // namespace

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    WeddingBook book;
    book.loadFromFile(INFO_FILE, RECORDS_FILE);
    showSplash();
    showMainMenu(book);
    return 0;
}
