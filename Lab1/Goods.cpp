#include "Goods.h"

#include <iostream>
#include <format>
#include <cstring>
#include <stdexcept>

Goods::Goods() 
  : name(new char[1]{'\0'}),
    receiptDate(""),
    price(0),
    quantity(0) {
    aliveObjects++;
    // std::cout << "Default constructor\n";
}

Goods::Goods(
    const char* name,
    std::string receiptDate,
    double price,
    int quantity) 
  : name(new char[std::strlen(name) + 1]),
    receiptDate(receiptDate),
    price(price > 0 ? price : 0),
    quantity(quantity > 0 ? quantity : 0) {
    aliveObjects++;
    std::strcpy(this->name, name);

    // std::cout << "Parameterized constructor: " << name << '\n';
}

Goods::Goods(const Goods& other) 
  : name(new char[std::strlen(other.name) + 1]),
    receiptDate(other.receiptDate),
    price(other.price),
    quantity(other.quantity) {
    aliveObjects++;
    std::strcpy(name, other.name);

    // std::cout << "Copy constructor: " << name << '\n';
}

Goods::~Goods() {
    aliveObjects--;
    // std::cout << "Destuction " << name << "\n";

    delete[] name;
}

Goods& Goods::operator=(const Goods& other) {
    if (this != &other) {
        char* newName = new char[std::strlen(other.name) + 1];

        std::strcpy(newName, other.name);

        delete[] name;

        name = newName;
        receiptDate = other.receiptDate;
        price = other.price;
        quantity = other.quantity;
    }
    
    return *this;
}

Goods Goods::operator+(const Goods& other) const {
    if (std::strcmp(this->getName(), other.getName()) != 0 ||
       this->getReceiptDate() != other.getReceiptDate()) {
        throw std::invalid_argument("it's not possible to combine these objects\n");
    }
    if (this->getQuantity() == 0 && other.getQuantity() == 0) {
        throw ZeroQuantityError("could not calculate new price cause both quantiny are zero");
    }

    double newPrice = (this->getPrice() * this->getQuantity() + other.getPrice() * other.getQuantity()) /(this->getQuantity() + other.getQuantity());
    int newQuantity = this->getQuantity() + other.getQuantity();

    return Goods(this->getName(), this->getReceiptDate(), newPrice, newQuantity);
}

Goods operator-(const Goods& left, const Goods& right) {
    if (std::strcmp(left.getName(), right.getName()) != 0 ||
       left.getReceiptDate() != right.getReceiptDate()) {
        throw std::invalid_argument("it's not possible to subtract these objects\n");
    }

    if (left.getQuantity() - right.getQuantity() < 0) {
        throw std::invalid_argument("left operand has no enough quantity");
    }

    double newPrice = left.getPrice();
    int newQuantity = left.getQuantity() - right.getQuantity();

    return Goods(left.getName(), left.getReceiptDate(), newPrice, newQuantity);
}

Goods& Goods::operator++() {
    int quantity = this->getQuantity();
    this->setQuantity(++quantity);
    return *this;
}

Goods Goods::operator++(int) {
    Goods copyGoods = *this;
    int quantity = this->getQuantity();
    this->setQuantity(++quantity);
    return copyGoods;
}

std::ostream& Goods::write(std::ostream& os) const {
    os << getName() << '|'
        << getReceiptDate() << '|'
        << getPrice() << '|'
        << getQuantity();

    return os;
}

std::istream& Goods::read(std::istream& is) {
    std::string name, receiptDate;
    double price;
    int quantity;
    char separator;

    if (getline(is >> std::ws, name, '|') &&
        getline(is, receiptDate, '|') &&
        (is >> price) &&
        is.get(separator) && separator == '|' &&
        (is >> quantity) &&
        price >= 0 && quantity >= 0) {
        *this = Goods(name.c_str(), receiptDate, price, quantity);
    } else {
        is.setstate(std::ios::failbit); 
    }

    return is;
}

std::ofstream& Goods::write(std::ofstream& os) const {
    if (std::strlen(getName()) > maxStringLength ||
        getReceiptDate().size() > maxStringLength) {
        os.setstate(std::ios::failbit);
        return os;
    }

    int nameLength = std::strlen(getName());
    os.write(reinterpret_cast<const char*>(&nameLength), sizeof(nameLength));
    os.write(getName(), nameLength);

    int dateLength = getReceiptDate().size();
    os.write(reinterpret_cast<const char*>(&dateLength), sizeof(dateLength));
    os.write(getReceiptDate().c_str(), dateLength);

    double price = getPrice();
    os.write(reinterpret_cast<const char*>(&price), sizeof(price));

    int quantity = getQuantity();
    os.write(reinterpret_cast<const char*>(&quantity), sizeof(quantity));

    return os;
}

std::ifstream& Goods::read(std::ifstream& is) {
    int nameLength = 0;
    if(!is.read(reinterpret_cast<char*>(&nameLength), sizeof(nameLength)) ||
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
    
    double price = 0;
    if (!is.read(reinterpret_cast<char*>(&price), sizeof(price))) {
        is.setstate(std::ios::failbit);
        return is;
    }

    int quantity = 0;
    if (!is.read(reinterpret_cast<char*>(&quantity), sizeof(quantity))) {
        is.setstate(std::ios::failbit);
        return is;
    }

    if(price < 0 || quantity < 0 ) {
        is.setstate(std::ios::failbit);
        return is;
    }

    *this = Goods(name.c_str(), date, price, quantity);
    return is;
}

std::ostream& operator<<(std::ostream& os, const Goods& item) {
    return item.write(os);
}

std::istream& operator>>(std::istream& is, Goods& item) {
    return item.read(is);
}

std::ofstream& operator<<(std::ofstream& os, const Goods& item) {
    return item.write(os);
}

std::ifstream& operator>>(std::ifstream& is, Goods& item) {
    return item.read(is);
}

Goods::operator double() const {
    return this->getPrice() * this->getQuantity();
}
 
void Goods::setPrice(double price) {
    if (price > 0) {
        this->price = price;
    } else {
        throw std::invalid_argument("The price has to be > 0");
    }
}

void Goods::setQuantity(int quantity) {
    if (quantity >= 0) {
        this->quantity = quantity;
    } else {
        throw std::invalid_argument("The quantity has to be >= 0");
    }
}

const char* Goods::getName() const {
    return name;
}

std::string Goods::getReceiptDate() const {
    return receiptDate;
}

double Goods::getPrice() const {
    return price;
}

int Goods::getQuantity() const {
    return quantity;
}

void Goods::markup(double percent) {
    if(percent <= 0) {
        throw std::invalid_argument("The markup has to be more than 0");
    }
    price = price * (1 + percent/100);
}

void Goods::discount(double percent) {
    if (!(percent >= 0.0 && percent <= 100.0)) {
        throw std::invalid_argument("The discount has to be between 0 and 100 per cents");
    }
    price = price * (1 - percent/100);
}

std::string Goods::toString() const {
    return std::format("Товар: {},\nДата получения: {},\nЦена: {},\nКоличество: {}", name, receiptDate, price, quantity);
}

int Goods::alive() {
    return aliveObjects;
}

