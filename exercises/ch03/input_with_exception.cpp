// SPDX-License-Identifier: GPL-3.0-only
// 『入門 モダンC++』§3.1.1〜§3.1.3 を読みながら打ち込んだもの。
// サンプル: https://github.com/oreilly-japan/introducing-cpp-ja

#include <exception>
#include <iostream>

double get_number(std::istream &input_stream)
{
    double number{};
    input_stream >> number;
    if (input_stream)
    {
        return number;
    }
    throw std::exception{};
}

int main()
{
    try
    {
        std::cout << "Please enter a number.\n>";
        double number = get_number(std::cin);
        std::cout << "Got " << number << " thanks!\n";
    }
    catch (const std::exception &e)
    {
        // std::cerr << e.what() << '\n';
        std::cout << "Something went wrong\n";
    }
}
