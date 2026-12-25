/*
168. Excel 表列名称

给你一个整数 columnNumber ，返回它在 Excel 表中相对应的列名称。

1 <= columnNumber <= 2^31 - 1
*/
#include <bits/stdc++.h>
using namespace std;

string convertToTitle(int columnNumber) {
    string ans = "";
    while(columnNumber) {
        columnNumber--;
        ans += (char) ( columnNumber% 26) + 'A';
        columnNumber /= 26;
    }
    reverse(ans.begin(), ans.end());
    return ans; 
}

int main() {
    int columnNumber = 2147483647;
    cout << convertToTitle(columnNumber) << "\n";
    return 0;
}