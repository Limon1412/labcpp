#include "GoodsList.h"

#include <iostream>
#include <stdexcept>

GoodsList::~GoodsList() {
    while (head != nullptr) {
        Node* next = head->next;
        delete head;
        head = next;
    }
}

void GoodsList::addGood(Goods& good) {
    insertGood(nodesCount, good);
}

void GoodsList::deleteLastGood() {
    if (nodesCount != 0) {
        deleteGoodByIndex(nodesCount - 1);
    }
}

void GoodsList::insertGood(int index, Goods& good) {
    if (index < 0 || index > nodesCount) {
        throw std::out_of_range("GoodsList insertion index is out of range");
    }

    if (index == 0) {
        head = new Node{&good, head};
    } else {
        Node* previous = head;
        for (int i = 1; i < index; ++i) {
            previous = previous->next;
        }
        previous->next = new Node{&good, previous->next};
    }
    ++nodesCount;
}

void GoodsList::deleteGoodByIndex(int index) {
    if (index < 0 || index >= nodesCount) {
        throw std::out_of_range("GoodsList deletion index is out of range");
    }

    Node* removed = head;
    if (index == 0) {
        head = head->next;
    } else {
        Node* previous = head;
        for (int i = 1; i < index; ++i) {
            previous = previous->next;
        }
        removed = previous->next;
        previous->next = removed->next;
    }
    delete removed;
    --nodesCount;
}

Goods* GoodsList::findGoodByName(const std::string& name) const {
    for (const Node* node = head; node != nullptr; node = node->next) {
        if (name == node->data->getName()) {
            return node->data;
        }
    }
    return nullptr;
}

void GoodsList::printAllGoods() const {
    for (const Node* node = head; node != nullptr; node = node->next) {
        std::cout << node->data->toString() << "\n\n";
    }
}
