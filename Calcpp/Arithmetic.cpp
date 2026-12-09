#include "Arithmetic.hpp"

namespace arithmetic
{
    double math(char op, double operand1, double operand2)
    {
        // Вычисляем арифметику
        if (op == '+')
        {
            return (operand1 + operand2);
        }

        if (op == '-')
        {
            return (operand1 - operand2);
        }

        if (op == '*')
        {
            return (operand1 * operand2);
        }

        if (op == '/')

        {
            return (operand1 / operand2);
        }
        return 0;
    };
};