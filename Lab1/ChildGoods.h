#pragma once

#include "Goods.h"

#include <string>


class ChildGoods : public Goods {
private:
    int minAge;
    std::string toyType;

    std::ostream& write(std::ostream& os) const override;
    std::istream& read(std::istream& is) override;
    std::ofstream& write(std::ofstream& os) const override;
    std::ifstream& read(std::ifstream& is) override;

public:
    ChildGoods();
    ChildGoods(const char* name,
          std::string receiptDate,
          double price, 
          int quantity,
          int minAge,
          std::string toyType);


    int getMinAge() const;
    std::string getToyType() const;

    bool checkAge(int age) const;

    std::string toString() const override; 
};
