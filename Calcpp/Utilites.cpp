#include "Utilites.h"
#include "Registers.h"

#include <stack>
#include <windows.h>
#include <iomanip>


Utilites::Utilites() {}

bool Utilites::isNumber(const std::string &line) const
{ // Определяем является ли полученная строка числом
    if (line.empty())
        return false;
    std::stringstream ss(line);
    double d;
    return (ss >> d) && (ss >> std::ws).eof();
}

void Utilites::printRegs(std::stack<double> myStack) 
{ // Выводим значения регистров
    char regNum = 0;

    for (char index = 0; index < 10; index++)
    {
        if (!myStack.empty())
        {
            std::cout << myStack.top() << "                                                                " << std::endl;
            myStack.pop();
        }
        else
        {
            std::cout << "" << "                                                                " << std::endl;
        }
        if (index == 1)
        {
            std::cout << "----------------" << std::endl;
        }
    }
}

void Utilites::drawMenu(std::stack<double> regs, double result, std::string input, std::string message)
{ // Отрисовка меню
    std::cout << "\033[2J\033[H";
    std::cout << "Калькулятор\n";
    std::cout << "c - сброс, e - выход, Enter - ввод\n";
    std::cout << "================================================================\n";
    std::cout << "Значения регистров:\n";
    printRegs(regs);
    std::cout << "================================================================\n";
    std::cout << "Результат: ";
    if (message.empty())
    {
        std::cout << result;
    }
    else
    {
        std::cout << message;
    }
    std::cout << "                                                                " << std::endl;
    std::cout << "Введите значение в регистр или команду: << " << input;
}

void Utilites::setupIO()
{ // Включаем поддержку ANSI комманд в строке Windows
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);

    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    std::cout << std::setprecision(15);
}
