#include<iostream>

int recur(int a)
{
    if(a == 1)
    {
        return a;
    }

    recur(--a);
}


int main()
{
    int b = recur(10);
    //std::cout << b;
    std::cout << 101/21;
}