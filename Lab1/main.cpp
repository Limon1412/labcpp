#include "Goods.h"
#include "ChildGoods.h"
#include "MilkGoods.h"
#include "GoodsService.h"
#include "GoodsList.h"

#include <iostream>
#include <cstring>
#include <stdexcept>
#include <new>


int main() {
    //lab1
    // std::cout << "----------------Lab1------------------\n";
    Goods goods1;
    // std::cout << goods1.toString() << "\n\n";

    Goods goods2("Ноутбук", "2010.10.10", 15000, 15);


    goods2.setPrice(20000);
    // std::cout << goods2.toString() << "\n\n";
    goods2.setQuantity(10);
    // std::cout << goods2.toString() << "\n\n";
    
    goods2.markup(15);
    // std::cout << goods2.getPrice() << "\n\n";
    goods2.discount(10);
    // std::cout << goods2.getPrice() << "\n\n";

    Goods goods3 = goods2;

    /*
    if (goods2.getName() != goods3.getName()) {
        std::cout << "Different addresses" << "\n";
    } else {
        std::cout << "Same addresses" << "\n";
    }
    */
     
    goods1 = goods3;
    // std::cout << "Название: " << goods1.getName() << "\nЦена: " << goods1.getPrice() << "\nКоличество: " << goods1.getQuantity() << "\n";

    Goods* goods4 = new Goods("Пк", "2009.09.09", 30000, 5);
    // std::cout << goods4->toString() << "\n\n";


    //lab2
    // std::cout << "----------------Lab2------------------\n";
    // std::cout << "Объекты до создания 5-8: " << Goods::alive() << "\n";
    goods1.setPrice(100);
    goods1.setQuantity(10);
    goods3.setPrice(200);
    goods3.setQuantity(2); //goods1 и goods3 одинаковые кроме количества и цены

    Goods goods5 = goods1 + goods3;
    Goods goods6 = goods1 - goods3;

    // std::cout << "a + b " << goods5.toString() << "\n";
    // std::cout << "a - b" << goods6.toString() << "\n\n";

    // std::cout << static_cast<double>(goods1) << "\n\n";

    Goods goods7 = goods1++;
    // std::cout << "copy: " << goods7.toString() << "\n";
    // std::cout << "original: " << goods1.toString() << "\n\n";

    Goods goods8 = ++goods1;
    // std::cout << "copy: " << goods8.toString() << "\n";
    // std::cout << "original: " << goods1.toString() << "\n\n";

    // std::cout << "Объекты после создания 5-8: " << Goods::alive() << "\n";


    delete goods4;

    // std::cout << "Объекты после удаления goods4: " << Goods::alive() << "\n";

    //lab3
    std::cout << "----------------Lab3------------------\n";
    Goods goodInOut;

    std::cout << "ОПЕРАТОРЫ << И >>\n\n";

    std::cout << "Введите товар в формате:\n"
              << "Название|Дата|Цена|Количество\n";

    if (std::cin >> goodInOut) {
        std::cout << "Вы ввели:\n" << goodInOut << '\n';
    } else {
        std::cerr << "Ошибка ввода!\n";
    }

    std::cout << "ТЕКСТОВЫЕ ФАЙЛЫ\n\n";

    GoodsService goodsService1;
    goodsService1.addGood(Goods("Телефон", "2007.12.14", 150000, 25));
    goodsService1.addGood(Goods("Ноутбук", "2007.12.15", 56789, 12));
    goodsService1.addGood(Goods("Планшет", "2007.12.16", 78123, 9));
    if (goodsService1.writeToFile("goods.txt")) {
        std::cout << "Товары сохранены\n";
    } else {
        std::cerr << "Ошибка сохранения\n";
    }

    GoodsService goodsService2;
    if (goodsService2.loadFromFile("goods.txt")) {
        goodsService2.printAllGoods();
    } else {
        std::cerr << "Ошибка загрузки\n";
    }

    std::cout << "БИНАРНЫЕ ФАЙЛЫ\n\n";
    
    if (goodsService1.writeToFileBinary("goods.dat")) {
        std::cout << "Товары сохранены(БИНАРНЫЙ)\n";
    } else {
        std::cerr << "Ошибка сохранения(БИНАРНЫЙ)\n";
    }

    goodsService2.vectorClear();
    if (goodsService2.loadFromFileBinary("goods.dat")) {
        goodsService2.printAllGoods();
    } else {
        std::cerr << "Ошибка загрузки(БИНАРНЫЙ)\n";
    }

    //lab4
    // std::cout << "----------------Lab4------------------\n";
    // std::cout << "ДЕТСКИЕ ТОВАРЫ\n\n";

    ChildGoods childGood("Конструктор", "2022.02.22", 2500, 10, 6, "building blocks");
    // std::cout << childGood.toString();

    // std::cout << "проверка при 5 годах:";
    // std::cout << childGood.checkAge(5) << '\n';

    // std::cout << "проверка при 6 годах:";
    // std::cout << childGood.checkAge(6) << '\n';

    ChildGoods toyCopy = childGood;
    /*
    std::cout << "COPY: " << toyCopy.toString() << '\n';
    if (toyCopy.getName() == childGood.getName()) {
        std::cout << "the same addresses of string`s names(toy)\n";
    } else {
        std::cout << "different addresses of string`s names(toy)\n";
    }

    Goods& virtualCallToy = childGood;
    std::cout << virtualCallToy.toString() << '\n';
    */

    // std::cout << "МОЛОЧНЫЕ ТОВАРЫ\n\n";

    MilkGoods milkGood("молоко","2026.11.13", 100, 19, "2026.11.15");
    // std::cout << "ПЕРЕСЧЕТ ЦЕНЫ ПРИ НЕИСТЕЧЕННОМ СРОКЕ: ";
    milkGood.recalculationPrice("2026.11.15", 20);
    // std::cout << milkGood.getPrice() << '\n';

    // std::cout << "ПЕРЕСЧЕТ ЦЕНЫ ПРИ ИСТЕЧЕННОМ СРОКЕ: ";
    milkGood.recalculationPrice("2026.11.16", 20);
    // std::cout << milkGood.getPrice() << '\n';

    // std::cout << "ПЕРЕСЧЕТ ЦЕНЫ ПРИ ИСТЕЧЕННОМ СРОКЕ НО ПОВТОРНО: ";
    milkGood.recalculationPrice("2026.11.16", 20);
    // std::cout << milkGood.getPrice() << '\n';

    MilkGoods milkCopy = milkGood;
    /*
    if (milkCopy.getName() == milkGood.getName()) {
        std::cout << "the same addresses of string`s names(milk)\n";
    } else {
        std::cout << "different addresses of string`s names(milk)\n";
    }

    std::cout << "Copy: " << milkCopy.toString() << '\n';

    Goods& virtualCallMilk = milkGood;
    std::cout << virtualCallMilk.toString() << '\n';
    */
    
    //lab5
    std::cout << "----------------Lab5------------------\n";
    GoodsList* goodsList = new GoodsList();
    goodsList->printAllGoods();
    goodsList->deleteLastGood();

    goodsList->addGood(goods2);
    goodsList->addGood(milkGood);
    goodsList->addGood(childGood);
    goodsList->printAllGoods();
    std::cout << "--------------------------------------\n";

    goodsList->insertGood(0, goodInOut);
    goodsList->insertGood(2, goods1);
    goodsList->insertGood(5, goods8);
    goodsList->printAllGoods();
    std::cout << "--------------------------------------\n";

    Goods* foundGood1 = goodsList->findGoodByName("молоко");
    Goods* foundGood2 = goodsList->findGoodByName("сметана");

    if(foundGood1 != nullptr){
        std::cout << "foundGood1: " << foundGood1->toString() << '\n';
    } else {
        std::cout << "Good with your name wasn`t found" << '\n';
    }
    if(foundGood2 != nullptr){
        std::cout << "foundGood2: " << foundGood2->toString() << '\n';
    } else {
        std::cout << "Good with your name wasn`t found" << '\n';
    }
    std::cout << "--------------------------------------\n";

    goodsList->deleteLastGood();
    goodsList->printAllGoods();

    goodsList->deleteGoodByIndex(0);
    goodsList->printAllGoods();
    std::cout << "----------------Lab6------------------\n";

    Goods goodOne("ПК", "2022.02.22", 15000, 0);
    Goods goodTwo("ПК", "2022.02.22", 35000, 0);

    try {
        Goods goodThree = goodOne + goodTwo;
    } catch (const ZeroQuantityError& ex) {
        std::cerr << ex.what() << '\n';
    }

    try {
        goodsList->deleteGoodByIndex(-1);
    } catch (const std::out_of_range& ex) {
        std::cerr << "Ошибка с индексами: " << ex.what() << '\n';
    }

    try {
        goodOne.discount(150);
    } catch (const std::invalid_argument& ex) {
        std::cerr << "Неправильный аргумент: " << ex.what() << '\n';
    }

    try {
        goodsList->insertGood(0, goods2);
    } catch (const std::bad_alloc& e) {
        std::cerr << "Не удалось выделить память. " << e.what() << '\n';
    }

    try {
        throw std::bad_alloc{};
    } catch (const std::bad_alloc& e) {
        std::cerr << "Имитация нехватки памяти. " << e.what() << '\n';
    }

    std::cout << "Программа продолжила работу после обработки исключений.\n";
    delete goodsList;
}
