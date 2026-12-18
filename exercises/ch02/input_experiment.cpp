// SPDX-License-Identifier: GPL-3.0-only
// 『入門 モダンC++』のサンプル chapter_02/input_experiment.cpp を打ち込んだもの。
// サンプル: https://github.com/oreilly-japan/introducing-cpp-ja

#include <iostream>
#include <limits>
#include <limits>

int main()
{
    const double largest = std::numeric_limits<double>::max();
    std::cout << "Please enter a number up to " << largest << ".\n>";
    double number{};
    std::cin >> number;
    std::cout << number << "\n";
    if (!std::cin.eof() && std::cin.peek()!='\n')
    {
        std::cout << "Unused input\n";
    }
}