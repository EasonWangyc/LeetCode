/*
171. Excel 表列序号

给你一个字符串 columnTitle ，表示 Excel 表格中的列名称。返回 该列名称对应的列序号 。

1 <= columnTitle.length <= 7
columnTitle 仅由大写英文组成
columnTitle 在范围 ["A", "FXSHRXW"] 内
*/
#include <bits/stdc++.h>
using namespace std;

int titleToNumber(string columnTitle) {
    int ans = 0;
    for(char c : columnTitle) {
        ans = ans * 26 + (c - 'A' + 1);
    }
    return ans;
}

int main() {
    string columnTitle = "AB";
    cout << titleToNumber(columnTitle) << "\n";
    return 0;
}