#pragma once
#include <stack>

class Registers
{
private:
    std::stack<double> regs;

public:
    Registers();

    char getLength() const;

    std::stack<double> getRegs() const;

    void push(double newElement);

    double getOut();

    void clear();
};