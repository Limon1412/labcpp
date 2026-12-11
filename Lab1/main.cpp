#include "ChildGoods.h"
#include "Goods.h"
#include "GoodsList.h"
#include "MilkGoods.h"

#include <cstring>
#include <iostream>
#include <vector>

namespace {

void demonstrateBasics() {
    // Лабораторная работа 1
    std::cout << "----------------Lab1------------------\n";
    Goods assigned;
    Goods laptop("Ноутбук", "2010.10.10", 15000, 15);
    laptop.setPrice(20000);
    laptop.setQuantity(10);
    laptop.markup(15);
    std::cout << "Цена после наценки " << laptop.getPrice() << '\n';
    laptop.discount(10);
    std::cout << "Цена после уценки " << laptop.getPrice() << '\n';

    Goods copy = laptop;
    assigned = copy;
    std::cout << std::boolalpha << "У копии отдельный массив для названия? "
              << (laptop.getName() != copy.getName()) << '\n';
    std::cout << assigned.toString() << "\n\n";

    Goods* desktop = new Goods("ПК", "2009.09.09", 30000, 5);

    // Лабораторная работа 2
    std::cout << "----------------Lab2------------------\n";
    std::cout << "Счётчик до операций " << Goods::alive() << '\n';

    assigned.setPrice(100);
    assigned.setQuantity(10);
    copy.setPrice(200);
    copy.setQuantity(2);
    const Goods sum = assigned + copy;
    const Goods difference = assigned - copy;
    std::cout << "Сложение партий\n" << sum.toString() << '\n';
    std::cout << "Вычитание партий\n" << difference.toString() << '\n';
    std::cout << "Стоимость первой партии " << static_cast<double>(assigned) << '\n';

    const Goods before = assigned++;
    std::cout << "Постфиксный ++. Было " << before.getQuantity()
              << ", стало " << assigned.getQuantity() << '\n';
    const Goods after = ++assigned;
    std::cout << "Префиксный ++. Результат " << after.getQuantity()
              << ", текущее количество " << assigned.getQuantity() << '\n';
    std::cout << "Счётчик после операций " << Goods::alive() << '\n';

    delete desktop;
    std::cout << "Счётчик после delete " << Goods::alive() << "\n\n";
}

bool demonstrateFiles() {
    // Лабораторная работа 3
    std::cout << "----------------Lab3------------------\n";
    std::cout << "Введите товар в формате Название|Дата|Цена|Количество\n";
    Goods enteredGood;
    if (std::cin >> enteredGood) {
        std::cout << "Введённый товар\n" << enteredGood << '\n';
    } else {
        std::cerr << "Не удалось прочитать товар с клавиатуры.\n";
    }

    const std::vector<Goods> goodsToSave{
        Goods("Телефон", "2007.12.14", 150000, 25),
        Goods("Ноутбук", "2007.12.15", 56789, 12),
        Goods("Планшет", "2007.12.16", 78123, 9)
    };

    std::vector<Goods> goodsFromText;
    const bool textOk = Goods::writeToFile("goods.txt", goodsToSave) &&
                        Goods::loadFromFile("goods.txt", goodsFromText);
    if (textOk) {
        std::cout << "\nЗагружено из goods.txt\n";
        for (const Goods& good : goodsFromText) {
            std::cout << good << '\n';
        }
    } else {
        std::cerr << "Ошибка записи или чтения goods.txt\n";
    }

    std::vector<Goods> goodsFromBinary;
    const bool binaryOk = Goods::writeToFileBinary("goods.dat", goodsToSave) &&
                          Goods::loadFromFileBinary("goods.dat", goodsFromBinary);
    if (binaryOk) {
        std::cout << "\nЗагружено из goods.dat\n";
        for (const Goods& good : goodsFromBinary) {
            std::cout << good << '\n';
        }
    } else {
        std::cerr << "Ошибка записи или чтения goods.dat\n";
    }

    return textOk && binaryOk;
}

void demonstrateInheritance() {
    // Лабораторная работа 4
    std::cout << "\n----------------Lab4------------------\n";
    ChildGoods toy("Конструктор", "2022.02.22", 2500, 10, 6, "конструктор");
    MilkGoods milk("Молоко", "2026.11.13", 100, 19, "2026.11.15");
    const ChildGoods toyCopy = toy;
    const MilkGoods milkCopy = milk;
    const Goods& toyView = toyCopy;
    const Goods& milkView = milkCopy;

    std::cout << toyView.toString() << "\n\n" << milkView.toString() << "\n\n";
    std::cout << std::boolalpha;
    std::cout << "Возраст 5 лет подходит? " << toy.checkAge(5) << '\n';
    std::cout << "Возраст 6 лет подходит? " << toy.checkAge(6) << '\n';
    std::cout << "У копии игрушки своё название? "
              << (toyCopy.getName() != toy.getName() &&
                  std::strcmp(toyCopy.getName(), toy.getName()) == 0) << '\n';
    std::cout << "У копии молочного товара своё название? "
              << (milkCopy.getName() != milk.getName() &&
                  std::strcmp(milkCopy.getName(), milk.getName()) == 0) << '\n';

    milk.recalculationPrice("2026.11.15", 20);
    std::cout << "Цена в день окончания срока годности " << milk.getPrice() << '\n';
    milk.recalculationPrice("2026.11.16", 20);
    std::cout << "Цена после уценки на 20 % " << milk.getPrice() << '\n';
    milk.recalculationPrice("2026.11.16", 20);
    std::cout << "Цена после повторной попытки уценки " << milk.getPrice() << '\n';
}

void demonstrateList() {
    // Лабораторная работа 5
    std::cout << "\n----------------Lab5------------------\n";
    Goods laptop("Ноутбук", "2007.12.15", 56789, 12);
    Goods tablet("Планшет", "2007.12.16", 78123, 9);
    ChildGoods toy("Конструктор", "2022.02.22", 2500, 10, 6, "конструктор");
    MilkGoods milk("Молоко", "2026.11.13", 100, 19, "2026.11.15");

    GoodsList goods;
    goods.addGood(laptop);
    goods.addGood(toy);
    goods.addGood(milk);
    goods.insertGood(1, tablet);

    std::cout << "После добавления трёх товаров и одной вставки\n\n";
    goods.printAllGoods();

    if (const Goods* found = goods.findGoodByName("Молоко")) {
        std::cout << "Результат поиска\n" << found->toString() << "\n\n";
    }

    goods.deleteLastGood();
    goods.deleteGoodByIndex(0);
    std::cout << "После удаления последнего и первого товаров\n\n";
    goods.printAllGoods();
}

}

int main() {
    demonstrateBasics();
    const bool filesOk = demonstrateFiles();
    demonstrateInheritance();
    demonstrateList();
    return filesOk ? 0 : 1;
}
