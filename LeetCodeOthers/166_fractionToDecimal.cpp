/*
166. 分数到小数

给定两个整数，分别表示分数的分子 numerator 和分母 denominator，以 字符串形式返回小数 。

如果小数部分为循环小数，则将循环的部分括在括号内。

如果存在多个答案，只需返回 任意一个 。

对于所有给定的输入，保证 答案字符串的长度小于 10^4 。

注意，如果分数可以表示为有限长度的字符串，则 必须 返回它。

-2^31 <= numerator, denominator <= 2^31 - 1
denominator != 0
*/
#include <bits/stdc++.h>
using namespace std;

string fractionToDecimal(int numerator, int demoninator) {
    long long a = numerator, b = demoninator;
    string sign = a * b < 0 ? "-" : "";
    a = abs(a);
    b = abs(b);
    long long q = a / b, r = a % b;
    if(r == 0) return sign + to_string(q);
    string ans = sign + to_string(q) + ".";
    // <出现数字,出现位置>
    unordered_map<long long, int> mp = {{r, ans.size()}};
    while(r) {
        // 竖式除法计算余数
        r *= 10;
        q = r / b;
        r = r % b;
        ans += q + '0';
        // 如果出现过，说明找到了循环节的初始点
        if(mp.contains(r)) {
            int pos = mp[r];
            return ans.substr(0, pos) + "(" + ans.substr(pos) + ")";
        }
        mp[r] = ans.size();
    }
    return ans;
}

int main() {
    int numerator = 4;
    int denominator = -333;
    cout << fractionToDecimal(numerator, denominator) << "\n";
    return 0;
}