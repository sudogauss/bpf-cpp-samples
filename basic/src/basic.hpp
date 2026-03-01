#pragma once

#include <string>
#include <vector>

namespace basic
{

    struct BasicStruct
    {
        int intData;
        float floatData;
    };

    class BasicClass
    {
    public:
        BasicClass(std::string name) : counter(0), name(name) {}
        virtual ~BasicClass();
        std::string getName() { return this->name; }
        void pushData(BasicStruct &&d) { this->data.push_back(d); }
        void pushData(const BasicStruct &d) { this->data.push_back(d); }
        virtual void count(int limit);

    private:
        int counter;
        std::string name;
        std::vector<BasicStruct> data;
    };

    class BasicClassChild : public BasicClass
    {
    public:
        BasicClassChild(std::string name) : BasicClass(name) {}
        virtual ~BasicClassChild();
        void count(int limit) override;
    };
};