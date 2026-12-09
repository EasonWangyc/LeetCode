/*
135. 分发糖果

n 个孩子站成一排。

给你一个整数数组 ratings 表示每个孩子的评分。

你需要按照以下要求，给这些孩子分发糖果：

每个孩子 至少 分配到 1 个糖果。
相邻两个孩子中，评分 更高 的那个会获得更多的糖果。
请你给每个孩子分发糖果，计算并返回需要准备的 最少 糖果数目。

1 <= n == ratings.length <= 5*10^4
0 <= ratings[i] <= 5*10^4
*/
#include <bits/stdc++.h>
using namespace std;

int candy(vector<int>& ratings) {
    int n = ratings.size();
    int ans = n; // 先每个人分一个
    for(int i = 0; i < n; i++) {
        // 找递增+递减构成的山峰
        int start = (i > 0 && ratings[i - 1] < ratings[i]) ? i - 1 : i;
        // 严格递增段
        while(i + 1 < n && ratings[i] < ratings[i + 1]) i++;
        int top = i;
        // 寻找递减段
        while(i + 1 < n && ratings[i] > ratings[i + 1]) i++;
        // 递增等差数列：start(0),start+1(1),...,top-1(top-start-1)
        long long inc = (long long)(top - start) * (long long)(0 + top - start - 1) / 2;
        // 递减等差数列：top+1(i-top-1),...,i-1(1),,i(0)
        long long dec = (long long)(i - top) * (long long)(i - top - 1 + 0) / 2;
        // 山峰处的值为左右两侧累积的最大值
        ans += inc + dec + max(top - start, i - top);
    }
    return ans;
}

int main() {
    vector<int> ratings = {1, 0, 2};
    cout << candy(ratings) << "\n";
    return 0;
}