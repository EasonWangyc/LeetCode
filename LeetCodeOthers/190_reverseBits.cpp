/*
190. 颠倒二进制位

颠倒给定的 32 位有符号整数的二进制位。

0 <= n <= 2^31 - 2
n 为偶数
*/
#include <bits/stdc++.h>
using namespace std;

int reverseBits(int n) {
    int ans = 0;
    for(int i = 0; i < 32; i++) {
        ans <<= 1;
        ans |= n & 1;
        n >>= 1;
    }
    return ans;
}

int main() {
    cout << reverseBits(43261596) << " " << reverseBits(2147483644) << "\n";
    return 0;
}