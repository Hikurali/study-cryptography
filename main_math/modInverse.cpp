#include "../libary/modInverse.h"


int modInverse(int d, int phi)
{
    return (d % phi + phi) % phi;
}