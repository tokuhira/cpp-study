// SPDX-License-Identifier: GPL-3.0-only
// 『入門 モダンC++』§2.5 を読みながら打ち込んだもの。
// サンプル: https://github.com/oreilly-japan/introducing-cpp-ja

#include <cassert>
#include <limits>
#include <iostream>
#include <istream>
#include <sstream>

[[nodiscard]] bool get_number(
    std::istream &input_stream,
    double &number)
{
    input_stream >> number;
    if (input_stream)
    {
        return true;
    }
    else
    {
        input_stream.clear();
        input_stream.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n');

        return false;
    }
}

void test_code()
{
    {
        double value{};
        std::stringstream input{"1"};
        const bool OK = get_number(input, value);
        assert(OK);
        assert(value == 1);
    }

    {
        double value{};
        std::stringstream input{"q"};
        const bool OK = get_number(input, value);
        assert(!OK);
    }

    {
        double value{};
        std::stringstream input{"q\n1"};
        const bool OK1 = get_number(input, value);
        assert(!OK1);
        const bool OK2 = get_number(input, value);
        assert(OK2);
        assert(value == 1);
    }
}

int main()
{
    test_code();

    double number{};
    std::cout << "Please enter a number.\n>";
    const bool ok = get_number(std::cin, number);
    if (ok)
    {
        std::cout << "Got " << number << ", thanks!\n";
    }
    else
    {
        std::cout << "Something went wrong\n";
        std::cout << "Please enter a number.\n>";
        const bool ok_now = get_number(std::cin, number);
        if (ok_now)
        {
            std::cout << "Got " << number << ", thanks!\n";
        }
        else
        {
            std::cout << "Something went wrong again\n";
        }
    }
}