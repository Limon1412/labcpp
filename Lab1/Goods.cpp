#include "Goods.h"

#include <cmath>
#include <cstring>
#include <format>
#include <fstream>
#include <limits>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string_view>

namespace {

constexpr int maxStringLength = 10000;

bool validValues(double price, int quantity) {
    return std::isfinite(price) && price >= 0 && quantity >= 0;
}

bool readTextRecord(std::istream& record, Goods& item) {
    std::string name;
    std::string date;
    double price = 0;
    int quantity = 0;

    if (!std::getline(record, name, '|') || !std::getline(record, date, '|') ||
        !(record >> price) || record.get() != '|' || !(record >> quantity) ||
        !validValues(price, quantity) || !(record >> std::ws).eof()) {
        return false;
    }

    item = Goods(name.c_str(), date, price, quantity);
    return true;
}

bool fitsText(std::string_view field) {
    return field.find_first_of("|\r\n") == std::string_view::npos;
}

bool fitsBinary(std::string_view field) {
    return field.size() <= maxStringLength;
}

void writeString(std::ofstream& out, std::string_view value) {
    const int length = static_cast<int>(value.size());
    out.write(reinterpret_cast<const char*>(&length), sizeof(length));
    out.write(value.data(), length);
}

bool readString(std::ifstream& in, std::string& value) {
    int length = 0;
    if (!in.read(reinterpret_cast<char*>(&length), sizeof(length)) ||
        length < 0 || length > maxStringLength) {
        return false;
    }
    value.resize(length);
    return static_cast<bool>(in.read(value.data(), length));
}

}

Goods::Goods() 
  : name(new char[1]{'\0'}),
    receiptDate(""),
    price(0),
    quantity(0) {
    aliveObjects++;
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

}

Goods::Goods(const Goods& other) 
  : name(new char[std::strlen(other.name) + 1]),
    receiptDate(other.receiptDate),
    price(other.price),
    quantity(other.quantity) {
    aliveObjects++;
    std::strcpy(name, other.name);

}

Goods::~Goods() {
    aliveObjects--;

    delete[] name;
}

Goods& Goods::operator=(const Goods& other) {
    if (this != &other) {
        std::string newDate = other.receiptDate;
        char* newName = new char[std::strlen(other.name) + 1];

        std::strcpy(newName, other.name);

        delete[] name;

        name = newName;
        receiptDate.swap(newDate);
        price = other.price;
        quantity = other.quantity;
    }
    
    return *this;
}

Goods Goods::operator+(const Goods& other) const {
    if (std::strcmp(name, other.name) != 0 || receiptDate != other.receiptDate) {
        throw std::invalid_argument("it's not possible to combine these objects\n");
    }
    const int newQuantity = quantity + other.quantity;
    if (newQuantity == 0) {
        throw std::domain_error("Cannot combine two goods with zero quantity");
    }

    const double newPrice = (price * quantity + other.price * other.quantity) / newQuantity;
    return Goods(name, receiptDate, newPrice, newQuantity);
}

Goods operator-(const Goods& left, const Goods& right) {
    if (std::strcmp(left.name, right.name) != 0 || left.receiptDate != right.receiptDate) {
        throw std::invalid_argument("it's not possible to subtract these objects\n");
    }

    const int newQuantity = left.quantity - right.quantity;
    if (newQuantity < 0) {
        throw std::invalid_argument("left operand has no enough quantity");
    }

    return Goods(left.name, left.receiptDate, left.price, newQuantity);
}

Goods& Goods::operator++() {
    setQuantity(quantity + 1);
    return *this;
}

Goods Goods::operator++(int) {
    Goods before = *this;
    ++(*this);
    return before;
}

std::ostream& operator<<(std::ostream& out, const Goods& item) {
    return out << item.name << '|' << item.receiptDate << '|'
               << item.price << '|' << item.quantity;
}

std::istream& operator>>(std::istream& in, Goods& item) {
    std::string line;
    if (std::getline(in, line)) {
        std::istringstream record(line);
        record.imbue(in.getloc());
        if (!readTextRecord(record, item)) {
            in.setstate(std::ios::failbit);
        }
    }
    return in;
}

std::ofstream& operator<<(std::ofstream& out, const Goods& item) {
    if (!fitsBinary(item.name) || !fitsBinary(item.receiptDate) ||
        !validValues(item.price, item.quantity)) {
        out.setstate(std::ios::failbit);
        return out;
    }

    writeString(out, item.name);
    writeString(out, item.receiptDate);
    out.write(reinterpret_cast<const char*>(&item.price), sizeof(item.price));
    out.write(reinterpret_cast<const char*>(&item.quantity), sizeof(item.quantity));
    return out;
}

std::ifstream& operator>>(std::ifstream& in, Goods& item) {
    std::string name;
    std::string date;
    double price = 0;
    int quantity = 0;

    if (readString(in, name) && readString(in, date) &&
        in.read(reinterpret_cast<char*>(&price), sizeof(price)) &&
        in.read(reinterpret_cast<char*>(&quantity), sizeof(quantity)) &&
        validValues(price, quantity)) {
        item = Goods(name.c_str(), date, price, quantity);
    } else {
        in.setstate(std::ios::failbit);
    }
    return in;
}

bool Goods::writeToFile(const std::string& file, const std::vector<Goods>& items) {
    for (const Goods& item : items) {
        if (!fitsText(item.name) || !fitsText(item.receiptDate) ||
            !validValues(item.price, item.quantity)) {
            return false;
        }
    }

    std::ofstream out(file);
    if (!out) {
        return false;
    }
    out.imbue(std::locale::classic());
    out.precision(std::numeric_limits<double>::max_digits10);

    std::ostream& text = out;
    for (const Goods& item : items) {
        if (!(text << item << '\n')) {
            return false;
        }
    }

    out.close();
    return static_cast<bool>(out);
}

bool Goods::loadFromFile(const std::string& file, std::vector<Goods>& items) {
    std::ifstream in(file);
    if (!in) {
        return false;
    }

    std::vector<Goods> loaded;
    std::string line;
    while (std::getline(in, line)) {
        if (line.find_first_not_of(" \t\r") == std::string::npos) {
            continue;
        }
        std::istringstream record(line);
        record.imbue(std::locale::classic());
        Goods item;
        if (!readTextRecord(record, item)) {
            return false;
        }
        loaded.push_back(item);
    }
    if (in.bad() || !in.eof()) {
        return false;
    }

    items.swap(loaded);
    return true;
}

bool Goods::writeToFileBinary(const std::string& file, const std::vector<Goods>& items) {
    if (items.size() > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
        return false;
    }
    for (const Goods& item : items) {
        if (!fitsBinary(item.name) || !fitsBinary(item.receiptDate) ||
            !validValues(item.price, item.quantity)) {
            return false;
        }
    }

    std::ofstream out(file, std::ios::binary);
    if (!out) {
        return false;
    }
    const int count = static_cast<int>(items.size());
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (const Goods& item : items) {
        if (!(out << item)) {
            return false;
        }
    }

    out.close();
    return static_cast<bool>(out);
}

bool Goods::loadFromFileBinary(const std::string& file, std::vector<Goods>& items) {
    std::ifstream in(file, std::ios::binary);
    int count = 0;
    if (!in.read(reinterpret_cast<char*>(&count), sizeof(count)) || count < 0) {
        return false;
    }

    std::vector<Goods> loaded;
    for (int i = 0; i < count; ++i) {
        Goods item;
        if (!(in >> item)) {
            return false;
        }
        loaded.push_back(item);
    }
    if (in.peek() != std::char_traits<char>::eof() || in.bad()) {
        return false;
    }

    items.swap(loaded);
    return true;
}

Goods::operator double() const {
    return price * quantity;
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

