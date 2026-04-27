#include<iostream>
#include<fcntl.h>
#include<io.h>
#include "./libary/gcd.h"
#include "./libary/extendedgcd.h"
#include "./libary/modInverse.h"
#include "./libary/modpow.h"



int main()
{
    std::setlocale(LC_ALL, "Russian");

    _setmode(_fileno(stdin), _O_U16TEXT);
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stderr), _O_U16TEXT);

    int p, q, n, phi, e, d, C, M;

    std::wcout << L"Введите p & q - ";
    std::wcin >> p >> q;
    n = p*q;
    phi = (p-1) * (q-1);

    std::wcout << L"\n" << L"Введите e - ";
    std::wcin >> e;

    if(gcd(phi, e) && e > 0 && e < phi)
    {
        std::tuple<int, int, int> t = extgcd(e, phi);

        d = std::get<0>(t);
        if(d < 0)
        {
            d = modInverse(d, phi);
        }

        std::wcout << L"\n" << L"Введите число дл яшифрования - ";
        std::wcin >> M;

        C = modpow(M,e,n);

        int D = modpow(C,d,n);

        std::wcout << L"\n" << L"Защифрованное - " << C << L"\n" << L"Дешфрованное - " << D;
    }
    

}