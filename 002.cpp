// 求两个整数的最大公约数

#include<iostream>
#include<cstdlib>
using namespace std;

long long gcd_ll(long long a,long long b)
{

    a = llabs(a);
    b = llabs(b);
    if(a==0 && b==0)
        return 0;

    return b == 0 ? a : gcd_ll(b, a % b);
}

int main()
{
    cout << gcd_ll(125, 5) << endl;
    return 0;
}