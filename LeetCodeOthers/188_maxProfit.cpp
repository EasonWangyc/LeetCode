/*
188. 买卖股票的最佳时机Ⅳ

给你一个整数数组 prices 和一个整数 k ，其中 prices[i] 是某支给定的股票在第 i 天的价格。

设计一个算法来计算你所能获取的最大利润。你最多可以完成 k 笔交易。也就是说，你最多可以买 k 次，卖 k 次。

注意：你不能同时参与多笔交易（你必须在再次购买前出售掉之前的股票）。

1 <= k <= 100
1 <= prices.length <= 1000
0 <= prices[i] <= 1000
*/
#include <bits/stdc++.h>
using namespace std;

int maxProfit(int k, vector<int>& prices) {
    // f[j][0]：第j轮不持股的最大利润
    // f[j][1]：第j轮持股的最大利润
    vector<array<int, 2>> f(k + 2, {INT_MIN / 2, INT_MIN / 2});
    for(int j = 1; j <= k + 1; j++) f[j][0]  = 0;
    for(int price : prices) {
        // 每一轮从后往前更新
        for(int j = k + 1; j > 0; j--) {
            f[j][0] = max(f[j][0], f[j][1] + price); // 从持股变为不持股即卖出
            f[j][1] = max(f[j][1], f[j - 1][0] - price);
        }
    }
    return f[k + 1][0];
}

int main() {
    int k = 2;
    vector<int> prices = {3, 2, 6, 5, 0, 3};
    cout << maxProfit(k, prices) << "\n";
    return 0;
}