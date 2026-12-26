#ifndef WEDDING_GIFT_RECORD_H
#define WEDDING_GIFT_RECORD_H

#include "Record.h"

class GiftRecord : public Record {
private:
    std::string guestName;
    Relation relation;
    Money giftMoney;
    std::string giftDescription;
    int tableNumber;
    bool attended;
    int companions;
    bool returned;
    Money returnMoney;
    std::string returnDescription;
    Date returnDate;

public:
    GiftRecord(int id,
               const Date& date,
               const std::string& guestName,
               Relation relation,
               const Money& giftMoney,
               const std::string& giftDescription,
               int tableNumber,
               bool attended,
               int companions,
               const std::string& remark);

    Money amount() const override { return giftMoney; }
    std::string typeName() const override { return "礼金"; }
    void display() const override;
    std::string toCSV() const override;

    const std::string& getGuestName() const { return guestName; }
    Relation getRelation() const { return relation; }
    const Money& getGiftMoney() const { return giftMoney; }
    const std::string& getGiftDescription() const { return giftDescription; }
    int getTableNumber() const { return tableNumber; }
    bool isAttended() const { return attended; }
    int getCompanions() const { return companions; }
    bool isReturned() const { return returned; }
    const Money& getReturnMoney() const { return returnMoney; }
    const std::string& getReturnDescription() const { return returnDescription; }
    const Date& getReturnDate() const { return returnDate; }

    void setGuestName(const std::string& value) { guestName = value; }
    void setRelation(Relation value) { relation = value; }
    void setGiftMoney(const Money& value) { giftMoney = value; }
    void setGiftDescription(const std::string& value) { giftDescription = value; }
    void setTableNumber(int value) { tableNumber = value; }
    void setAttended(bool value) { attended = value; }
    void setCompanions(int value) { companions = value; }

    void markReturn(const Money& money,
                    const std::string& description,
                    const Date& date);
    void restoreReturnState(bool isReturned,
                            const Money& money,
                            const std::string& description,
                            const Date& date);
};

#endif
