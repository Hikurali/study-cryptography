#include<iostream>
#include<fcntl.h>
#include<io.h>


void RSA()
{
    int p, q, n, e, d;
    std::wcin >> p >> q;

    n = p * q;

    int f = (p - 1) * (q - 1);
    
    
}



int main()
{
    std::setlocale(LC_ALL, "Russian");

    _setmode(_fileno(stdin), _O_U16TEXT);
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stderr), _O_U16TEXT);


}