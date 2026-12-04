/*
123. 买卖股票的最佳时机Ⅲ

给定一个数组，它的第 i 个元素是一支给定的股票在第 i 天的价格。

设计一个算法来计算你所能获取的最大利润。你最多可以完成 两笔 交易。

注意：你不能同时参与多笔交易（你必须在再次购买前出售掉之前的股票）。
*/
#include <bits/stdc++.h>
using namespace std;

int maxProfit(vector<int>& prices) {
    const int k = 2;
    // f[j][0]：第j轮不持股的最大利润
    // f[j][1]：第j轮持股的最大利润
    // j：0~k+1，0代表初始买入前的状态，
    vector<array<int, 2>> f(k + 2, {INT_MIN / 2, INT_MIN / 2});
    // 没有任何买卖动作，利润为0
    for(int j = 1; j <= k + 1; j++) f[j][0] = 0;
    for(int price : prices) {
        // 从后往前更新，需要保证更新时状态转移方程都是当前轮次
        for(int j = k + 1; j > 0; j--) {
            f[j][0] = max(f[j][0], f[j][1] + price);
            f[j][1] = max(f[j][1], f[j - 1][0] - price);
        }
    }
    return f[k + 1][0];
}

int main() {
    vector<int> prices = {3, 3, 5, 0, 0, 3, 1, 4};
    cout << maxProfit(prices) << "\n";
    return 0;
}