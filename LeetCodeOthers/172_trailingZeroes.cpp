/*
172. 阶乘后的零

给定一个整数 n ，返回 n! 结果中尾随零的数量。

提示 n! = n * (n - 1) * (n - 2) * ... * 3 * 2 * 1

0 <= n <= 10^4
*/
#include <bits/stdc++.h>
using namespace std;

int trailingZeroes(int n) {
    int ans = 0;
    // 由于2的因数个数远大于5，因此只要看因子5出现的次数
    // 对于前20个阶乘，每遇到5就会多一个末尾0，但是考虑25！，24！*25=24！*5*5，会有两个5与之前的2配对，直接多出两个0
    while(n) {
        n /= 5;
        ans += n;
    }
    return ans;
}

int main() {
    cout << trailingZeroes(5) << " " << trailingZeroes(25) << " " << trailingZeroes(100) << "\n";
    return 0;
}