/*
126. 单词接龙Ⅱ

按字典 wordList 完成从单词 beginWord 到单词 endWord 转化，一个表示此过程的 转换序列 是形式上像 beginWord -> s1 -> s2 -> ... -> sk 这样的单词序列，并满足：

每对相邻的单词之间仅有单个字母不同。
转换过程中的每个单词 si（1 <= i <= k）必须是字典 wordList 中的单词。注意，beginWord 不必是字典 wordList 中的单词。
sk == endWord
给你两个单词 beginWord 和 endWord ，以及一个字典 wordList 。请你找出并返回所有从 beginWord 到 endWord 的 最短转换序列 ，如果不存在这样的转换序列，返回一个空列表。每个序列都应该以单词列表 [beginWord, s1, s2, ..., sk] 的形式返回。
*/
#include <bits/stdc++.h>
using namespace std;

void dfs(const string& cur, const string& beginWord, unordered_map<string, vector<string>>& parents, vector<string>& path, vector<vector<string>>& ans) {
    if(cur == beginWord) {
        vector<string> validPath = path;
        reverse(validPath.begin(), validPath.end());
        ans.push_back(validPath);
        return;
    }
    for(const string& prev : parents[cur]) {
        path.push_back(prev);
        dfs(prev, beginWord, parents, path, ans);
        path.pop_back();
    }
}

vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
    unordered_set<string> dict(wordList.begin(), wordList.end());
    vector<vector<string>> ans;
    if(dict.find(endWord) == dict.end()) return ans;
    // bfs建图，构建最短路径前驱表 parents[nextWord] = {prev1, prev2, ...}
    unordered_map<string, vector<string>> parents;
    queue<string> q;
    q.push(beginWord);
    // 直接将dict剔除当前元素当作visited
    dict.erase(beginWord);
    bool found = false;
    while(!q.empty() && !found) {
        int size = q.size();
        unordered_set<string> layervisited;
        for(int k = 0; k < size; k++) {
            string cur = q.front();
            q.pop();
            string next = cur;
            for(int i = 0; i < (int)cur.size(); i++) {
                char origin = next[i];
                for(char c = 'a'; c <= 'z'; c++) {
                    if(c == origin) continue;
                    next[i] = c;
                    if(next == endWord) {
                        found = true;
                        parents[endWord].push_back(cur);
                    }else if(dict.count(next)) {
                        parents[next].push_back(cur);
                        // 只有该词在本层第一次被发现时才入队，避免同层重复入队
                        if(!layervisited.count(next)) {
                            layervisited.insert(next);
                            q.push(next);
                    }
                }
            }
            next[i] = origin; // 恢复
            }
        }
        for(const string& word : layervisited) dict.erase(word);
    }
    if(found == false) return ans;
    // 走到这里说明必定能找到
    // 反向dfs
    vector<string> path = {endWord};
    dfs(endWord, beginWord, parents, path, ans);
    return ans;
}

int main() {
    string beginWord = "hit";
    string endWord = "cog";
    vector<string> wordList = {"hot", "dot", "dog", "lot", "log", "cog"};
    vector<vector<string>> ans = findLadders(beginWord, endWord, wordList);
    for(auto &it : ans) {
        for(const string& word : it) cout << word << " ";
        cout << "\n";
    }
    return 0;
}