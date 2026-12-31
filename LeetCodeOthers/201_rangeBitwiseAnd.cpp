/*
201. 数字范围按位与

给你两个整数 left 和 right ，表示区间 [left, right] ，返回此区间内所有数字 按位与 的结果（包含 left 、right 端点）。
*/
#include <bits/stdc++.h>
using namespace std;

int rangeBitwiseAnd(int left, int right) {
    // 本质上就是找left和right二进制表示下的第一个不同的位置，然后将其
    int shift = 0;
    while(left < right)  {
        left >>= 1;
        right >>= 1;
        shift++;
    }
    return left << shift;
}

int main() {
    cout << rangeBitwiseAnd(1, 2147483647) << " " << rangeBitwiseAnd(5, 7) << "\n";
    return 0;
}