#include<iostream>
#include<fcntl.h>
#include<io.h>
#include "./libary/modpow.h"


int main()
{

    std::setlocale(LC_ALL, "Russian");

    _setmode(_fileno(stdout), _O_U16TEXT);

    int p, g, A, B, a, b, itog_1, itog_2;

    std::wcout << L"Введите\np(простое число)\ng(генератор)\nВведите - ";
    std::wcin >> p >> g;

    std::wcout << L"1-ый секрет - ";
    std::wcin >> a;
    std::wcout << L"\n2-ой секрет - ";
    std::wcin >> b;

    A = modpow(g, a, p);
    B = modpow(g, b, p);
    std::wcout << L"\nпервый отправляет - " << A << L"\nвторой отправляет - " << B;


    itog_1 = modpow(B, a, p);
    itog_2 = modpow(A, b, p);
    std::wcout << L"\nпервый расшифровал - " << itog_1 << L"\nвторой расщифровал - " << itog_2; 


    

    

}