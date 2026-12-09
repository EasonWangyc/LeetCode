/*
134. 加油站

在一条环路上有 n 个加油站，其中第 i 个加油站有汽油 gas[i] 升。

你有一辆油箱容量无限的的汽车，从第 i 个加油站开往第 i+1 个加油站需要消耗汽油 cost[i] 升。你从其中的一个加油站出发，开始时油箱为空。

给定两个整数数组 gas 和 cost ，如果你可以按顺序绕环路行驶一周，则返回出发时加油站的编号，否则返回 -1 。如果存在解，则 保证 它是 唯一 的。

n == gas.length == cost.length
1 <= n <= 10^5
0 <= gas[i], cost[i] <= 10^4
输入保证答案唯一。
*/
#include <bits/stdc++.h>
using namespace std;

int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
    int n = gas.size();
    int ans = 0, s = 0, min_s = 0; // s表示油量，min_s表示最小油量
    // 本质上是在minus_sum不小于0的情况下找到剩余油量最小的点
    for(int i = 0; i < n; i++) {
        s += gas[i] - cost[i];
        if(s < min_s) {
            min_s = s;
            ans = i + 1;
        }
    }
    return s < 0 ? -1 : ans;
}

int main() {
    vector<int> gas = {1, 2, 3, 4, 5};
    vector<int> cost = {3, 4, 5, 1, 2};
    cout << canCompleteCircuit(gas, cost) << "\n";
    return 0;
}