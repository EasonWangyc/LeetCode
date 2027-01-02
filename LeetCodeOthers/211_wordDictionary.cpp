/*
211. 添加与搜索单词 - 数据结构设计

请你设计一个数据结构，支持 添加新单词 和 查找字符串是否与任何先前添加的字符串匹配 。

实现词典类 WordDictionary ：

WordDictionary() 初始化词典对象
void addWord(word) 将 word 添加到数据结构中，之后可以对它进行匹配
bool search(word) 如果数据结构中存在字符串与 word 匹配，则返回 true ；否则，返回  false 。word 中可能包含一些 '.' ，每个 . 都可以表示任何一个字母。

1 <= word.length <= 25
addWord 中的 word 由小写英文字母组成
search 中的 word 由 '.' 或小写英文字母组成
最多调用 10^4 次 addWord 和 search
*/
#include <bits/stdc++.h>
using namespace std;

struct TrieNode {
    vector<TrieNode*> child;
    bool isEnd;
    TrieNode() {
        this->child = vector<TrieNode*>(26, nullptr);
        this->isEnd = false;
    }
};

class WordDictionary {
private:
    TrieNode* trie;

    void insert(TrieNode* root, const string& word) {
        TrieNode* node = root;
        for(char c: word) {
            if(node->child[c - 'a'] == nullptr) {
                node->child[c - 'a'] = new TrieNode();
            }
            node = node->child[c - 'a'];
        }
        node->isEnd = true;
    }

    bool dfs(const string& word, int index, TrieNode* node) {
        if(index == (int)word.length()) return node->isEnd;
        char ch = word[index];
        if(ch >= 'a' && ch <= 'z') {
            TrieNode* child = node->child[ch - 'a'];
            if(child != nullptr && dfs(word, index + 1, child)) return true;
        }else if(ch == '.') {
            for(int i = 0; i < 26; i++) {
                TrieNode* child = node->child[i];
                if(child != nullptr && dfs(word, index + 1, child)) return true;
            }
        }
        return false;
    }
public:
    WordDictionary() {
        trie = new TrieNode();
    }

    void addWord(string word) {
        insert(trie, word);
    }

    bool searchWord(string word) {
        return dfs(word, 0, trie);
    }
};

int main() {
    WordDictionary* wd = new WordDictionary();
    wd->addWord("bad");
    wd->addWord("dad");
    wd->addWord("mad");
    cout << boolalpha << wd->searchWord("pad") << "\n" << wd->searchWord("bad") << "\n" << wd->searchWord(".ad") << "\n" << wd->searchWord("b..") << "\n";
    return 0;
}