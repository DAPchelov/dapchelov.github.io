#include <conio.h>
#include <algorithm>

#include "Registers.h"
#include "Utilites.h"

int main()
{
    Utilites Utilites;

    double num1, num2, result = 0;
    Registers regs;
    std::string line, message = "";

    Utilites.setupIO();

    while (true)
    {
        // Рисуем меню
        Utilites.drawMenu(regs.getRegs(), result, line, message);
        message = ""; // Если было сообщение в меню, то стираем его чтобы отрисовать его только 1 раз до следующего ввода

        char ch = _getch(); // Читаем клавишу ввода с клавиатуры

        if (ch == '+' || ch == '-' || ch == '*' || ch == '/') // Блок отрабатывает мгновенные нажатия клавиш - операторов
        {
            std::replace(line.begin(), line.end(), ',', '.');
            if (!line.empty() && Utilites.isNumber(line)) // При получении оператора - загрузить строку текущую в регистр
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
            if (!line.empty() && Utilites.isNumber(line))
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
