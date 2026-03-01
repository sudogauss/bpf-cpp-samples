#include "basic.hpp"
#include <iostream>
#include <random>

using namespace basic;

BasicClass::~BasicClass() {
    this->data.clear();
    std::cout << "Calling BasicClass destructor" << std::endl;
}

void BasicClass::count(int limit) {
    std::random_device r;
    std::default_random_engine e(r());
    while(this->counter < limit) {
        ++(this->counter);
        std::uniform_real_distribution<float> real_dist(0.0f, static_cast<float>(this->counter));
        std::uniform_int_distribution<int> int_dist(0, (this->counter));

        BasicStruct d = BasicStruct{int_dist(e), real_dist(e)};
        this->pushData(d);
    }

    this->pushData(BasicStruct{0, 0.0f});
}

BasicClassChild::~BasicClassChild() {}

void BasicClassChild::count(int limit) {
    BasicClass::count(2 * limit);
}
