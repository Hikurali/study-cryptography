#include "../libary/extendedgcd.h"
#include<iostream>

std::tuple<int, int, int> extgcd(int a, int b)
{
    if(b == 0)
    {
        return {1, 0, a};
    }
    
    auto [x1, y1, gcd] = extgcd(b, a % b);

    int x = y1;
    int y = x1 - (a / b) * y1;

    return {x, y, gcd};
}