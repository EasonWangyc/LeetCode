/*
205. 同构字符串

给定两个字符串 s 和 t ，判断它们是否是同构的。

如果 s 中的字符可以按某种映射关系替换得到 t ，那么这两个字符串是同构的。

每个出现的字符都应当映射到另一个字符，同时不改变字符的顺序。不同字符不能映射到同一个字符上，相同字符只能映射到同一个字符上，字符可以映射到自己本身。

1 <= s.length <= 5 * 10^4
t.length == s.length
s 和 t 由任意有效的 ASCII 字符组成
*/
#include <bits/stdc++.h>
using namespace std;

bool isIsomorphic(string s, string t) {
    unordered_map<char, char> t2s, s2t;
    int n = s.length();
    for(int i = 0; i < n; i++) {
        if((s2t.find(s[i]) != s2t.end() && s2t[s[i]] != t[i]) ||
           (t2s.find(t[i]) != t2s.end() && t2s[t[i]] != s[i])) return false;
        s2t[s[i]] = t[i];
        t2s[t[i]] = s[i];
    }
    return true;
}

int main() {
    cout << boolalpha << isIsomorphic("f11", "b23") << " " << isIsomorphic("f11", "b22") << "\n";
    return 0;
}