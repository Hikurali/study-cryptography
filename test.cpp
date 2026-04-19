#include<iostream>
#include<fcntl.h>
#include<io.h>
#include<cwctype>




int main()
{
    setlocale(LC_ALL, "Russian");

    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stdin), _O_U16TEXT);
    _setmode(_fileno(stderr), _O_U16TEXT);



}