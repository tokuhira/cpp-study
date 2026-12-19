// SPDX-License-Identifier: GPL-3.0-only
// 『入門 モダンC++』§2.3.3 を読みながら打ち込んだもの。
// サンプル: https://github.com/oreilly-japan/introducing-cpp-ja

#include <iostream>

int main()
{
    std::cout << "Please enter a number.\n>";
    double number{};
    std::cin >> number;
    if (std::cin)
    {
        std::cout << number << "\n";
    }
    else
    {
        std::cout << "Something went wrong.\n";
    }
}