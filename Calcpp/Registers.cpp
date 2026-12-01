#include "Registers.h"
#include <stack>
#include <iostream>


Registers::Registers()
{
}

char Registers::getLength() const
{
    return regs.size();
}

std::stack<double> Registers::getRegs() const
{
    return regs;
}

void Registers::push(double newElement)
{
    regs.push(newElement);
};

double Registers::getOut()
{
    if (regs.empty()) {
        std::cerr << "Ошибка, регистр пуст" << std::endl;
        return 0;
    }
    double topElement = regs.top();
    regs.pop();
    return topElement;
};

void Registers::clear()
{
    while (!regs.empty())
    {
        regs.pop();
    }
}