#include "ChildGoods.h"

#include <format>
#include <cstring>


ChildGoods::ChildGoods()
            : Goods() {
    minAge = 0;
    toyType = "";
}

ChildGoods::ChildGoods(
    const char* name,
    std::string receiptDate,
    double price,
    int quantity,
    int minAge,
    std::string toyType) 
   : Goods(name, receiptDate, price, quantity),
     minAge(minAge),
     toyType(toyType) {}

bool ChildGoods::checkAge(int age) const{
    return age >= minAge;
}

int ChildGoods::getMinAge() const {
    return minAge;
}

std::string ChildGoods::getToyType() const {
    return toyType;
}

std::string ChildGoods::toString() const {
    return std::format("{},\nДетская игрушка\nТип: {}\nМинимальный возраст: {}\n", Goods::toString(), getToyType(), getMinAge());
}

std::ostream& ChildGoods::write(std::ostream& os) const {
    os << getName() << '|'
        << getReceiptDate() << '|'
        << getToyType() << '|'
        << getPrice() << '|'
        << getQuantity() << '|'
        << getMinAge();

    return os;
}

std::istream& ChildGoods::read(std::istream& is) {
    std::string name, receiptDate, toyType;
    double price;
    int quantity;
    char separator;
    int minAge;

    if (getline(is >> std::ws, name, '|') &&
        getline(is, receiptDate, '|') &&
        getline(is, toyType, '|') &&
        (is >> price) &&
        is.get(separator) && separator == '|' &&
        (is >> quantity) &&
        is.get(separator) && separator == '|' &&
        (is >> minAge) &&
        price >= 0 && quantity >= 0 && minAge >= 0) {
        *this = ChildGoods(name.c_str(), receiptDate, price, quantity, minAge, toyType);
    } else {
        is.setstate(std::ios::failbit);
    }

    return is;
}

std::ofstream& ChildGoods::write(std::ofstream& os) const {
    if (std::strlen(getName()) > Goods::maxStringLength ||
        getReceiptDate().size() > Goods::maxStringLength ||
        getToyType().size() > Goods::maxStringLength) {
        os.setstate(std::ios::failbit);
        return os;
    }

    int nameLength = std::strlen(getName());
    os.write(reinterpret_cast<const char*>(&nameLength), sizeof(nameLength));
    os.write(getName(), nameLength);

    int dateLength = getReceiptDate().size();
    os.write(reinterpret_cast<const char*>(&dateLength), sizeof(dateLength));
    os.write(getReceiptDate().c_str(), dateLength);

    int toyTypeLength = getToyType().size();
    os.write(reinterpret_cast<const char*>(&toyTypeLength), sizeof(toyTypeLength));
    os.write(getToyType().c_str(), toyTypeLength);

    double price = getPrice();
    os.write(reinterpret_cast<const char*>(&price), sizeof(price));

    int quantity = getQuantity();
    os.write(reinterpret_cast<const char*>(&quantity), sizeof(quantity));

    int minAge = getMinAge();
    os.write(reinterpret_cast<const char*>(&minAge), sizeof(minAge));

    return os;
}

std::ifstream& ChildGoods::read(std::ifstream& is) {
    int nameLength = 0;
    if (!is.read(reinterpret_cast<char*>(&nameLength), sizeof(nameLength)) ||
        nameLength < 0 || nameLength > Goods::maxStringLength) {
        is.setstate(std::ios::failbit);
        return is;
    }
    std::string name(nameLength, '\0');
    if (!is.read(name.data(), nameLength)) {
        is.setstate(std::ios::failbit);
        return is;
    }

    int dateLength = 0;
    if (!is.read(reinterpret_cast<char*>(&dateLength), sizeof(dateLength)) ||
        dateLength < 0 || dateLength > Goods::maxStringLength) {
        is.setstate(std::ios::failbit);
        return is;
    }
    std::string date(dateLength, '\0');
    if (!is.read(date.data(), dateLength)) {
        is.setstate(std::ios::failbit);
        return is;
    }

    int toyTypeLength = 0;
    if (!is.read(reinterpret_cast<char*>(&toyTypeLength), sizeof(toyTypeLength)) ||
        toyTypeLength < 0 || toyTypeLength > Goods::maxStringLength) {
        is.setstate(std::ios::failbit);
        return is;
    }
    std::string toyType(toyTypeLength, '\0');
    if (!is.read(toyType.data(), toyTypeLength)) {
        is.setstate(std::ios::failbit);
        return is;
    }

    double price = 0;
    int quantity = 0;
    int minAge = 0;
    if (!is.read(reinterpret_cast<char*>(&price), sizeof(price)) ||
        !is.read(reinterpret_cast<char*>(&quantity), sizeof(quantity)) ||
        !is.read(reinterpret_cast<char*>(&minAge), sizeof(minAge)) ||
        price < 0 || quantity < 0 || minAge < 0) {
        is.setstate(std::ios::failbit);
        return is;
    }

    *this = ChildGoods(name.c_str(), date, price, quantity, minAge, toyType);
    return is;
}


