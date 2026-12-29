/*
191. 位1的个数

给定一个正整数 n，编写一个函数，获取一个正整数的二进制形式并返回其二进制表达式中 设置位 的个数（也被称为汉明重量）。

1 <= n <= 2^31 - 1
*/
#include <bits/stdc++.h>
using namespace std;

int hammingWeights(int n) {
    int ans = 0;
    while(n) {
        ans += n & 1;
        n >>= 1;
    }
    return ans;
}

int main() {
    cout << hammingWeights(2147483647) << "\n";
    return 0;
}