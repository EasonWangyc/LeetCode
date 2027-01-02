/*
210. 课程表Ⅱ

现在你总共有 numCourses 门课需要选，记为 0 到 numCourses - 1。给你一个数组 prerequisites ，其中 prerequisites[i] = [ai, bi] ，表示在选修课程 ai 前 必须 先选修 bi 。

例如，想要学习课程 0 ，你需要先完成课程 1 ，我们用一个匹配来表示：[0,1] 。
返回你为了学完所有课程所安排的学习顺序。可能会有多个正确的顺序，你只要返回 任意一种 就可以了。如果不可能完成所有课程，返回 一个空数组 。

1 <= numCourses <= 2000
0 <= prerequisites.length <= numCourses * (numCourses - 1)
prerequisites[i].length == 2
0 <= ai, bi < numCourses
ai != bi
所有[ai, bi] 互不相同
*/
#include<bits/stdc++.h>
using namespace std;

vector<int> findOrder(int n, vector<vector<int>>& prerequisites) {
    vector<vector<int>> adj(n);
    vector<int> inDegree(n, 0);
    for(auto& pre : prerequisites) {
        adj[pre[1]].push_back(pre[0]);
        inDegree[pre[0]]++;
    }
    queue<int> q;
    for(int i = 0; i < n; i++) {
        if(inDegree[i] == 0) q.push(i);
    }
    int count = 0;
    vector<int> ans;
    while(!q.empty()) {
        int cur = q.front();
        q.pop();
        ans.push_back(cur);
        count++;
        for(auto& it : adj[cur]) {
            inDegree[it]--;
            if(inDegree[it] == 0) q.push(it);
        }
    }
    if(count < n) return {};
    return ans;
}

int main() {
    int n = 4;
    vector<vector<int>> prerequisites = {{1, 0}, {2, 0}, {3, 1}, {3, 2}};
    vector<int> ans = findOrder(n, prerequisites);
    for(auto& num : ans) cout << num << " ";
    cout << "\n";
    return 0;
}