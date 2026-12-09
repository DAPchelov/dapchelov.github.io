#include <conio.h>
#include <algorithm>

#include "Registers.h"
#include "Utilites.h"
#include "Arithmetic.hpp"

int main()
{
    Utilites Utilites;

    double operand1, operand2, result = 0;
    Registers regs;
    std::string line, message = "";

    Utilites.setupIO();

    while (true)
    {
        // Рисуем меню
        Utilites.drawMenu(regs.getRegs(), result, line, message);
        message = ""; // Если было сообщение в меню, то стираем его чтобы отрисовать его только 1 раз до следующего ввода

        char op = _getch(); // Читаем клавишу ввода с клавиатуры

        if (op == '+' || op == '-' || op == '*' || op == '/') // Блок отрабатывает мгновенные нажатия клавиш - операторов
        {
            std::replace(line.begin(), line.end(), ',', '.'); // Заменяем запятые на точки при вводе строки

            if (!line.empty() && Utilites.isNumber(line)) // При получении оператора - загрузить текущую строку в регистр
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
                operand1 = regs.getOut();
                operand2 = regs.getOut();

                if ((operand1 == 0) && (op == '/')) // Проверяем операцию деления на 0
                {
                    message = "Ошибка деления на 0";
                    regs.push(operand2);
                    regs.push(operand1);
                    continue;
                }

                // Вычисляем арифметику
                result = arithmetic::math(op, operand2, operand1);

                // Пушим результат вычисления в регистр
                regs.push(result);

                // Обнуляем дисплей в меню
                line = "";
                message = "";
                continue;
            }
        }

        if (op == '\r')
        { // Enter → конец строки, блок отрабатывающий многобуквенные команды по нажатию "Enter"
            std::replace(line.begin(), line.end(), ',', '.');
            if (!line.empty() && Utilites.isNumber(line))
            {
                regs.push(line);
                line = "";
            }
            continue;
        }

        if ((op == 'c') || (op == 'с'))
        { // Если поступает команда С (Clear) то очистить регистры
            regs.clear();
            line = "";
            message = "Регистры очищены";
            continue;
        }

        if (op == 'e')
        { // Если поступает команда выход, то прервать цикл
            break;
        }

        if (op == 8)
        { // Backspace. Укорачивает переменную ввода по нажатию "Backspace"
            if (!line.empty())
            {
                line.pop_back();
            }
            continue;
        }

        // Если ни одна из реакций не сработала на нажатие клавиши, то прибавляем значение клавиши к строке ввода
        line.push_back(op);
    }
    return 0;
};
