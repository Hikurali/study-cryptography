#include<iostream>
#include<fcntl.h>
#include<io.h>
#include "./libary/gcd.h"




int main()
{
    std::setlocale(LC_ALL, "Russian");

    _setmode(_fileno(stdin), _O_U16TEXT);
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stderr), _O_U16TEXT);

    int a, b;

    std::wcout << L"Введите числа\na и b - ";
    std::wcin >> a >> b;

    int res = gcd(a, b);

    std::wcout << L"НОД(" << a << L"," << b << L") = " << res;
}