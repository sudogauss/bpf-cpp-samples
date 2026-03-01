#include "basic.hpp"
#include <iostream>

int main() {
    auto basicClass = new basic::BasicClass("basic");
    basic::BasicClassChild basicClassChild("basicChild");
    basic::BasicClass* basicClassChildPtr = &basicClassChild;

    std::cout << "Basic class name is " << basicClass->getName() << std::endl;
    std::cout << "Basic child class name is " << basicClassChild.getName() << std::endl;
    std::cout << "Basic child class name (through parent) " << basicClassChildPtr->getName() << std::endl;

    basicClass->count(5);
    basicClassChildPtr->count(5);

    return 0;
}