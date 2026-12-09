#pragma once

#include <stack>
#include <windows.h>
#include <iomanip>

class Utilites
{
private:
    void printRegs(std::stack<double> myStack);

public:
    Utilites();

    bool isNumber(const std::string &line) const;

    void drawMenu(std::stack<double> regs, double result, std::string input, std::string message);

    void setupIO();
};