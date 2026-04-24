#include<iostream>
#include<fcntl.h>
#include<io.h>
#include "./libary/gcd.h"
#include "./libary/extendedgcd.h"




int main()
{
    std::setlocale(LC_ALL, "Russian");

    _setmode(_fileno(stdin), _O_U16TEXT);
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stderr), _O_U16TEXT);

    int a, b;

    std::wcout << L"Введите числа\na и b - ";
    std::wcin >> a >> b;

    auto res = extgcd(a, b);

    std::wcout << std::get<0>(res);
    std::wcout << std::get<1>(res);
    std::wcout << std::get<2>(res);

}