#include "Record.h"

std::string relationToString(Relation relation) {
    switch (relation) {
        case Relation::Relative: return "亲属";
        case Relation::Friend: return "朋友";
        case Relation::Colleague: return "同事";
        case Relation::Classmate: return "同学";
        case Relation::Neighbor: return "邻居";
        case Relation::Other: return "其他";
    }
    return "其他";
}

bool relationFromString(const std::string& text, Relation& out) {
    if (text == "亲属" || text == "Relative") { out = Relation::Relative; return true; }
    if (text == "朋友" || text == "Friend") { out = Relation::Friend; return true; }
    if (text == "同事" || text == "Colleague") { out = Relation::Colleague; return true; }
    if (text == "同学" || text == "Classmate") { out = Relation::Classmate; return true; }
    if (text == "邻居" || text == "Neighbor") { out = Relation::Neighbor; return true; }
    if (text == "其他" || text == "Other") { out = Relation::Other; return true; }
    return false;
}

std::string expenseCategoryToString(ExpenseCategory category) {
    switch (category) {
        case ExpenseCategory::Venue: return "场地";
        case ExpenseCategory::Catering: return "餐饮";
        case ExpenseCategory::Wedding: return "婚庆";
        case ExpenseCategory::Clothing: return "服装";
        case ExpenseCategory::Transport: return "交通";
        case ExpenseCategory::Other: return "其他";
    }
    return "其他";
}

bool expenseCategoryFromString(const std::string& text, ExpenseCategory& out) {
    if (text == "场地" || text == "Venue") { out = ExpenseCategory::Venue; return true; }
    if (text == "餐饮" || text == "Catering") { out = ExpenseCategory::Catering; return true; }
    if (text == "婚庆" || text == "Wedding") { out = ExpenseCategory::Wedding; return true; }
    if (text == "服装" || text == "Clothing") { out = ExpenseCategory::Clothing; return true; }
    if (text == "交通" || text == "Transport") { out = ExpenseCategory::Transport; return true; }
    if (text == "其他" || text == "Other") { out = ExpenseCategory::Other; return true; }
    return false;
}

Record::Record(int idValue, const Date& dateValue, const std::string& remarkValue)
    : id(idValue), date(dateValue), remark(remarkValue) {}

Record::~Record() {}
