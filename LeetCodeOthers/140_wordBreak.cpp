/*
140. 单词拆分Ⅱ

给定一个字符串 s 和一个字符串字典 wordDict ，在字符串 s 中增加空格来构建一个句子，使得句子中所有的单词都在词典中。以任意顺序 返回所有这些可能的句子。

注意：词典中的同一个单词可能在分段中被重复使用多次。
*/
#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    int n;
    string s;
    unordered_set<string> dict;
    vector<bool> canBreak;
    vector<string> path;
    vector<string> ans;

    string joinPath(vector<string>& path){
        string sentence;
        for(int i = 0; i < (int)path.size(); i++) {
            if(i > 0) sentence += ' ';
            sentence += path[i];
        }
        return sentence;
    };

    void backtrack(int start) {
        if(start == (int)s.size()) {
            ans.push_back(joinPath(path));
            return;
        }
        if(!canBreak[start]) return;
        for(int end = start + 1; end <= (int)s.size(); end++) {
            string word = s.substr(start, end - start);
            if(!dict.count(word)) continue;
            path.push_back(word);
            backtrack(end); //切出当前单词后下一个需要拆分的起始位置
            path.pop_back();
        }
    }

public:
    vector<string> wordBreak(string s, vector<string>& wordDict) {
        this->s = s;
        n = (int)s.length();
        dict.insert(wordDict.begin(), wordDict.end());
        // 类似139，预处理canBreak[i]来判断s[i,...,n-1]是否可拆分
        canBreak.assign(n + 1, false);
        canBreak[n] = true;
        for(int i = n - 1; i >= 0; i--) {
            for(int j = i + 1; j <= n; j++) {
                if(canBreak[j] && dict.count(s.substr(i, j - i))) {
                    canBreak[i] = true;
                    break;
                }
            }
        }
        path.clear();
        ans.clear();
        backtrack(0);
        return ans;
    }
};

int main() {
    Solution sol;
    string s = "catsanddog";
    vector<string> wordDict = {"cat", "cats", "and", "sand", "dog"};
    vector<string> ans = sol.wordBreak(s, wordDict);
    for(string str : ans) {
        cout << str << "\n";
    }
    return 0;
}