#include"../libary/modpow.h"


std::wstring in_second(int n)
{
    std::wstring step;

    while(n != 0)
    {
        step += (n%2) + L'0'; 
        n /= 2;
    }
    
    return step;
}


int modpow(int a, int n, int mod)
{
    int res = 1;
    a %= mod;

    std::wstring step = in_second(n);

    for(int i = 0; i < step.size(); ++i)
    {
        if(step[i] == L'1')
        {
            res = (a * res) % mod;
        }

        a = (a * a) % mod;
    }

    return res;
}
