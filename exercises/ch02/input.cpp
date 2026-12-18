// SPDX-License-Identifier: GPL-3.0-only
// 『入門 モダンC++』のサンプル chapter_02/input.cpp を打ち込み、int を double に変えたもの。
// サンプル: https://github.com/oreilly-japan/introducing-cpp-ja

#include <iostream>

int main()
{
    std::cout << "Please enter a number.\n>";
    double number{};
    std::cin >> number;
    std::cout << number << "\n";
}