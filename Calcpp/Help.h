#pragma once
#include <stack>

class Help
{
private:
    std::stack<double> regs;

public:
    Help();

    void help() const;
};