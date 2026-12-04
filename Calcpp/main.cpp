#include <iostream>
#include <windows.h>
#include <stack>
#include <sstream>
#include <conio.h>
#include <algorithm>
#include <iomanip>

#include "Registers.h"

void enableANSI()
{ // Включаем поддержку ANSI комманд в строке Windows
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}

bool isNumber(const std::string &line)
{ // Определяем является ли введёная строка числом
    if (line.empty())
        return false;
    std::stringstream ss(line);
    double d;
    return (ss >> d) && (ss >> std::ws).eof();
}

void printRegs(std::stack<double> myStack)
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

void drawMenu(std::stack<double> regs, double result, std::string input, std::string message)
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

int main()
{
    enableANSI();
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    std::cout << std::setprecision(15);

    double num1, num2, result = 0;
    Registers regs;
    std::string line, message = "";

    while (true)
    {
        // Рисуем меню
        drawMenu(regs.getRegs(), result, line, message);
        message = ""; // Если было сообщение в меню, то стираем его чтобы отрисовать его только 1 раз до следующего ввода

        char ch = _getch(); // Читаем клавишу ввода с клавиатуры

        if (ch == '+' || ch == '-' || ch == '*' || ch == '/') // Блок отрабатывает мгновенные нажатия клавиш - операторов
        {
            std::replace(line.begin(), line.end(), ',', '.');
            if (!line.empty() && isNumber(line)) // При получении оператора - загрузить строку текущую в регистр
            {
                regs.push(line);
                line = "";
            }

            if (regs.getLength() < 2) // Проверка наличия двух операндов для выполнения арифметики
            {
                message = "Ошибка, регистр пуст";
                line = "";
                continue;
            }
            else
            {
                // Достаём две переменных сверху из регистров
                num1 = regs.getOut();
                num2 = regs.getOut();

                // Вычисляем арифметику
                if (ch == '+')
                {
                    result = num2 + num1;
                }

                if (ch == '-')
                {
                    result = num2 - num1;
                }

                if (ch == '*')
                {
                    result = num2 * num1;
                }

                if (ch == '/')
                {
                    if (num1 == 0)
                    {
                        message = "Ошибка деления на 0";
                        regs.push(num2);
                        regs.push(num1);
                        continue;
                    }
                    else
                    {
                        result = num2 / num1;
                    }
                }

                // Пушим результат вычисления в регистр
                regs.push(result);

                // Обнуляем дисплей в меню
                line = "";
                message = "";
                continue;
            }
        }

        if (ch == '\r')
        { // Enter → конец строки, блок отрабатывающий многобуквенные команды по нажатию "Enter"
            std::replace(line.begin(), line.end(), ',', '.');
            if (!line.empty() && isNumber(line))
            {
                regs.push(line);
                line = "";
            }
            continue;
        }

        if ((ch == 'c') || (ch == 'с'))
        { // Если поступает команда С (Clear) то очистить регистры
            regs.clear();
            line = "";
            message = "Регистры очищены";
            continue;
        }

        if (ch == 'e')
        { // Если поступает команда выход, то прервать цикл
            break;
        }

        if (ch == 8)
        { // Backspace. Укорачивает переменную ввода по нажатию "Backspace"
            if (!line.empty())
            {
                line.pop_back();
            }
            continue;
        }

        // Если ни одна из реакций не сработала на нажатие клавиши, то прибавляем значение клавиши к строке ввода
        line.push_back(ch);
    }
    return 0;
};
