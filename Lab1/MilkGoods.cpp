#include "MilkGoods.h"

#include <format>
#include <cstring>


MilkGoods::MilkGoods()
            : Goods(),
              expirationDate("") {}

MilkGoods::MilkGoods(const char* name,
              std::string receiptDate,
              double price, 
              int quantity,
              std::string expirationDate)
             : Goods(name, receiptDate, price, quantity),
               expirationDate(expirationDate) {}

std::string MilkGoods::getExpirationDate() const {
    return expirationDate;
}

bool MilkGoods::recalculationPrice(std::string currentDate, int percentageReduction) {
    if (priceReduced) {
        return false;
    }
    
    if (percentageReduction <= 0 || percentageReduction > 100) {
        throw std::invalid_argument("The percentage of reduction should be between 1 and 100");
    }

    if (currentDate.empty() || getExpirationDate().empty()) {
        return false;
    }

    if (currentDate > getExpirationDate()) {
        discount(percentageReduction);
        priceReduced = true;
        return true;
    }

    return false;
}

std::string MilkGoods::toString() const {
    return std::format("{}\nМолочный товар\nСрок годности: {}", Goods::toString(), getExpirationDate());
}

std::ostream& MilkGoods::write(std::ostream& os) const {
    os << getName() << '|'
        << getReceiptDate() << '|'
        << getExpirationDate() << '|'
        << getPrice() << '|'
        << getQuantity();

    return os;
}

std::istream& MilkGoods::read(std::istream& is) {
    std::string name, receiptDate, expirationDate;
    double price;
    int quantity;
    char separator;

    if (getline(is >> std::ws, name, '|') &&
        getline(is, receiptDate, '|') &&
        getline(is, expirationDate, '|') &&
        (is >> price) &&
        is.get(separator) && separator == '|' &&
        (is >> quantity) &&
        price >= 0 && quantity >= 0) {
        *this = MilkGoods(name.c_str(), receiptDate, price, quantity, expirationDate);
    } else {
        is.setstate(std::ios::failbit);
    }

    return is;
}

std::ofstream& MilkGoods::write(std::ofstream& os) const {
    if (std::strlen(getName()) > Goods::maxStringLength ||
        getReceiptDate().size() > Goods::maxStringLength ||
        getExpirationDate().size() > Goods::maxStringLength) {
        os.setstate(std::ios::failbit);
        return os;
    }

    int nameLength = std::strlen(getName());
    os.write(reinterpret_cast<const char*>(&nameLength), sizeof(nameLength));
    os.write(getName(), nameLength);

    int dateLength = getReceiptDate().size();
    os.write(reinterpret_cast<const char*>(&dateLength), sizeof(dateLength));
    os.write(getReceiptDate().c_str(), dateLength);

    int expirationDateLength = getExpirationDate().size();
    os.write(reinterpret_cast<const char*>(&expirationDateLength), sizeof(expirationDateLength));
    os.write(getExpirationDate().c_str(), expirationDateLength);

    double price = getPrice();
    os.write(reinterpret_cast<const char*>(&price), sizeof(price));

    int quantity = getQuantity();
    os.write(reinterpret_cast<const char*>(&quantity), sizeof(quantity));

    return os;
}

std::ifstream& MilkGoods::read(std::ifstream& is) {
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

    int expirationDateLength = 0;
    if (!is.read(reinterpret_cast<char*>(&expirationDateLength), sizeof(expirationDateLength)) ||
        expirationDateLength < 0 || expirationDateLength > Goods::maxStringLength) {
        is.setstate(std::ios::failbit);
        return is;
    }
    std::string expirationDate(expirationDateLength, '\0');
    if (!is.read(expirationDate.data(), expirationDateLength)) {
        is.setstate(std::ios::failbit);
        return is;
    }

    double price = 0;
    int quantity = 0;
    if (!is.read(reinterpret_cast<char*>(&price), sizeof(price)) ||
        !is.read(reinterpret_cast<char*>(&quantity), sizeof(quantity)) ||
        price < 0 || quantity < 0) {
        is.setstate(std::ios::failbit);
        return is;
    }

    *this = MilkGoods(name.c_str(), date, price, quantity, expirationDate);
    return is;
}