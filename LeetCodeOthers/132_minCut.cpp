/*
132. 分割回文串Ⅱ

给你一个字符串 s，请你将 s 分割成一些子串，使每个子串都是回文串。

返回符合要求的 最少分割次数 。

1 <= s.length <= 2000
s 仅由小写英文字母组成
*/
#include <bits/stdc++.h>
using namespace std;

int minCut(string s) {
    int n = s.length();
    if(n <= 1) return 0;
    // 用isPal[j][i]：s[j...i]是否为回文串
    vector<vector<bool>> isPal(n, vector<bool>(n, false));
    for(int i = 0; i < n; i++) {
        // i升序，j降序，因为s[j, i]取决于s[j+1,i-1]，如果j也是升序，j+1未被更新
        // 状态转移方程：首先需要s[i]==s[j]，然后看子串长度，小于等于3为true，否则需要看子问题s[j+1,i-1]
        for(int j = i; j >= 0; j--) {
            if(s[i] == s[j] && (i - j <= 2 || isPal[j + 1][i - 1])) isPal[j][i] = true;
        }
    }
    vector<int> dp(n, n); // dp[i]表示s[0...i]的最小切分次数，n为上限
    for(int i = 0; i < n; i++) {
        if(isPal[0][i]) {
            dp[i] = 0;
            continue;
        }
        // 0~i共有i种切分可能，枚举切分位置，切分后左边为0...j-1，对应dp[j-1]，右边为[j...i]，需要判断isPal[j][i]
        for(int j = 1; j <= i; j++) {
            if(isPal[j][i]) dp[i] = min(dp[i], dp[j - 1] + 1);
        }
    }
    return dp[n - 1];
}

int main() {
    string s = "aabdcssmsmss";
    cout << minCut(s) << "\n";
    return 0;
}