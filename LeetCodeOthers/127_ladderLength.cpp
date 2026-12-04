/*
127. 单词接龙

字典 wordList 中从单词 beginWord 到 endWord 的 转换序列 是一个按下述规格形成的序列 beginWord -> s1 -> s2 -> ... -> sk：

每一对相邻的单词只差一个字母。
对于 1 <= i <= k 时，每个 si 都在 wordList 中。注意， beginWord 不需要在 wordList 中。
sk == endWord
给你两个单词 beginWord 和 endWord 和一个字典 wordList ，返回 从 beginWord 到 endWord 的 最短转换序列 中的 单词数目 。如果不存在这样的转换序列，返回 0 。
*/
#include <bits/stdc++.h>
using namespace std;

int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
    unordered_set<string> set(wordList.begin(), wordList.end());
    if(set.find(endWord) == set.end()) return 0;
    unordered_map<string, int> visited;
    queue<string> q;
    q.push(beginWord);
    visited.insert(pair<string, int>(beginWord, 1));
    while(!q.empty()) {
        string word = q.front();
        q.pop();
        int path = visited[word];
        for(int i = 0; i < (int)word.size(); i++) {
            string newWord = word;
            for(int j = 0; j < 26; j++) {
                newWord[i] = 'a' + j;
                if(newWord == endWord) return path + 1;
                // 哈希map判断newWord没有被访问过
                if(set.find(newWord) != set.end() && visited.find(newWord) == visited.end()) {
                    visited.insert(pair<string, int>(newWord, path + 1));
                    q.push(newWord);
                }
            }
        }
    }
    return 0;
}

int main() {
    string beginWord = "hit";
    string endWord = "cog";
    vector<string> wordList = {"hot", "dot", "dog", "lot", "log", "cog"};
    cout << ladderLength(beginWord, endWord, wordList)  << "\n";
    return 0;
}