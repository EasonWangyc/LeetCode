/*
133. 克隆图

给你无向 连通 图中一个节点的引用，请你返回该图的 深拷贝（克隆）。

图中的每个节点都包含它的值 val（int） 和其邻居的列表（list[Node]）。

class Node {
    public int val;
    public List<Node> neighbors;
}
 

测试用例格式：

简单起见，每个节点的值都和它的索引相同。例如，第一个节点值为 1（val = 1），第二个节点值为 2（val = 2），以此类推。该图在测试用例中使用邻接列表表示。

邻接列表 是用于表示有限图的无序列表的集合。每个列表都描述了图中节点的邻居集。

给定节点将始终是图中的第一个节点（值为 1）。你必须将 给定节点的拷贝 作为对克隆图的引用返回。
*/
#include <bits/stdc++.h>
using namespace std;

class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};

// dfs+哈希表记录已克隆节点
class Solution {
private:
    unordered_map<Node*, Node*> visited;
public:
    Node* cloneGraph(Node* node) {
        if(!node) return nullptr;
        if(visited.count(node)) return visited[node];
        Node* cloneNode = new Node(node->val);
        visited[node] = cloneNode;
        for(Node* n : node->neighbors) {
            cloneNode->neighbors.push_back(cloneGraph(n));
        }
        return cloneNode;
    }
};

void printGraph(Node* start) {
    if (!start) {
        cout << "[]\n";
        return;
    }

    unordered_map<int, Node*> nodes;
    unordered_set<Node*> seen;
    auto collect = [&](auto& self, Node* cur) -> void {
        if (!cur || seen.count(cur)) return;
        seen.insert(cur);
        nodes[cur->val] = cur;
        for (Node* nxt : cur->neighbors) {
            self(self, nxt);
        }
    };
    collect(collect, start);

    for (const auto& [val, cur] : nodes) {
        cout << "Node " << val << " (" << cur << ") -> ";
        for (Node* nxt : cur->neighbors) {
            cout << nxt->val << " ";
        }
        cout << "\n";
    }
}

Node* buildSampleGraph() {
    Node* n1 = new Node(1);
    Node* n2 = new Node(2);
    Node* n3 = new Node(3);
    Node* n4 = new Node(4);

    n1->neighbors = {n2, n4};
    n2->neighbors = {n1, n3};
    n3->neighbors = {n2, n4};
    n4->neighbors = {n1, n3};

    return n1;
}

int main() {
    Node* origin = buildSampleGraph();
    Solution sol;
    Node* cloned = sol.cloneGraph(origin);
    cout << "=== Original ===\n";
    printGraph(origin);
    cout << "=== Cloned ===\n";
    printGraph(cloned);
    return 0;
}