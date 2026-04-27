#include<iostream>
#include<fcntl.h>
#include<io.h>

std::wstring in_second(int n)
{
    std::wstring n_sec;
    if (n == 0) return L"0";
    while(n != 0)
    {
        if(n % 2 == 0)
        {
            n_sec += L"0";
        }else
        {
            n_sec += L"1";
        }

        n /= 2;
    }
   

    return n_sec;
}


int modpow(int a, int n, int mod)
{
    std::wstring step = in_second(n);
    int res = 1;
    a %= mod;

    for(int i = 0; i < step.size(); ++i)
    {
        if(step[i] != L'0')
        {
            res = (a * res) % mod;
        }

        a = (a * a) % mod;
    }
    return res;
    


}


int main()
{
    std::setlocale(LC_ALL, "Russian");


    _setmode(_fileno(stdin), _O_U16TEXT);
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stderr), _O_U16TEXT);

    int a, n, mod;
    std::wcout << L"число и степень и mod -  ";
    std::wcin >> a >> n >> mod;
    std::wcout << L"\n" << modpow(a, n, mod);
}