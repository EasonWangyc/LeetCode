/*
173. 二叉搜索树迭代器

实现一个二叉搜索树迭代器类BSTIterator ，表示一个按中序遍历二叉搜索树（BST）的迭代器：
BSTIterator(TreeNode root) 初始化 BSTIterator 类的一个对象。BST 的根节点 root 会作为构造函数的一部分给出。指针应初始化为一个不存在于 BST 中的数字，且该数字小于 BST 中的任何元素。
boolean hasNext() 如果向指针右侧遍历存在数字，则返回 true ；否则返回 false 。
int next()将指针向右移动，然后返回指针处的数字。
注意，指针初始化为一个不存在于 BST 中的数字，所以对 next() 的首次调用将返回 BST 中的最小元素。

你可以假设 next() 调用总是有效的，也就是说，当调用 next() 时，BST 的中序遍历中至少存在一个下一个数字。
*/
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

TreeNode* buildTreeNode(const vector<string>& nodes){
    if(nodes.empty() || nodes[0] == "null") return nullptr;
    TreeNode* root = new TreeNode(stoi(nodes[0]));
    queue<TreeNode*> nodeQueue;
    nodeQueue.push(root);
    int index = 1;
    // 由于队列先进先出的特性下一层循环会先处理同一层的left再处理right
    while(!nodeQueue.empty() && index < (int)nodes.size()){
        TreeNode* cur = nodeQueue.front();
        nodeQueue.pop();
        if(index < (int)nodes.size() && nodes[index] != "null"){
            cur->left = new TreeNode(stoi(nodes[index]));
            nodeQueue.push(cur->left);
        }
        index++;
        if(index < (int)nodes.size() && nodes[index] != "null"){
            cur->right = new TreeNode(stoi(nodes[index]));
            nodeQueue.push(cur->right);
        }
        index++;
    }
    return root;
}

class BSTIterator {
private:
    void inorder(TreeNode* root, vector<int>& res) {
        if(!root) return;
        inorder(root->left, res);
        res.push_back(root->val);
        inorder(root->right, res);
    }
    vector<int> generateBSTVector(TreeNode* root) {
        vector<int> res;
        inorder(root, res);
        return res;
    }
    vector<int> nums;
    int index;
public:
    BSTIterator(TreeNode* root) : nums(generateBSTVector(root)), index(0) {}
    
    int next() {
        return nums[index++];
    }
    
    bool hasNext() {
        return (index < (int)nums.size());
    }
};

int main() {
    vector<string> nodes = {"7", "3", "15", "null", "null", "9", "20"};
    TreeNode* root = buildTreeNode(nodes);
    BSTIterator bsti(root);
    cout << bsti.next() << "\n";
    cout << bsti.next() << "\n";
    cout << boolalpha << bsti.hasNext() << "\n";
    cout << bsti.next() << "\n";
    cout << boolalpha << bsti.hasNext() << "\n";
    cout << bsti.next() << "\n";
    cout << boolalpha << bsti.hasNext() << "\n";
    cout << bsti.next() << "\n";
    cout << boolalpha << bsti.hasNext() << "\n";
    return 0;
}