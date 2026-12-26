#include "GiftRecord.h"

#include <sstream>

GiftRecord::GiftRecord(int idValue,
                       const Date& dateValue,
                       const std::string& guestNameValue,
                       Relation relationValue,
                       const Money& giftMoneyValue,
                       const std::string& giftDescriptionValue,
                       int tableNumberValue,
                       bool attendedValue,
                       int companionsValue,
                       const std::string& remarkValue)
    : Record(idValue, dateValue, remarkValue),
      guestName(guestNameValue),
      relation(relationValue),
      giftMoney(giftMoneyValue),
      giftDescription(giftDescriptionValue),
      tableNumber(tableNumberValue),
      attended(attendedValue),
      companions(companionsValue),
      returned(false),
      returnMoney(),
      returnDescription(),
      returnDate() {}

void GiftRecord::display() const {
    std::cout << "[" << id << "] " << date << "  " << guestName
              << " (" << relationToString(relation) << ")  " << giftMoney
              << "  桌号:" << tableNumber
              << "  到场:" << (attended ? "是" : "否")
              << "  随行:" << companions
              << "  礼品:" << (giftDescription.empty() ? "-" : giftDescription)
              << "  回礼:" << (returned ? returnMoney.toString() : "待回礼")
              << "  备注:" << (remark.empty() ? "-" : remark) << "\n";
}

std::string GiftRecord::toCSV() const {
    std::ostringstream oss;
    oss << "G," << id << "," << date.toString() << "," << guestName << ","
        << relationToString(relation) << "," << giftMoney.toString() << ","
        << giftDescription << "," << tableNumber << ","
        << (attended ? "1" : "0") << "," << companions << ","
        << (returned ? "1" : "0") << "," << returnMoney.toString() << ","
        << returnDescription << "," << (returned ? returnDate.toString() : "") << ","
        << remark;
    return oss.str();
}

void GiftRecord::markReturn(const Money& money,
                            const std::string& description,
                            const Date& date) {
    returnMoney = money;
    returnDescription = description;
    returnDate = date;
    returned = true;
}

void GiftRecord::restoreReturnState(bool isReturned,
                                    const Money& money,
                                    const std::string& description,
                                    const Date& date) {
    returned = isReturned;
    returnMoney = money;
    returnDescription = description;
    returnDate = date;
}
