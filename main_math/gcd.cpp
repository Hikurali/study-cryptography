#include "../libary/gcd.h"
#include<iostream>

int gcd(int a, int b)
{
    int res = 0;
    while(b != 0)
    {
        int tmp = a % b;
        if(tmp == 1)
        {
            res = 1;
            break;
        }
        else if(tmp == 0)
        {
            res = b;
            break;
        }
        else{
            a = b;
            b = tmp;
        }
    }
    return res;
}


