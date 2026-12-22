/*
149. 直线上最多的点数

给你一个数组 points ，其中 points[i] = [xi, yi] 表示 X-Y 平面上的一个点。求最多有多少个点在同一条直线上。

1 <= points.length <= 300
points[i].length == 2
-10^4 <= xi, yi <= 10^4
points 中的所有点 互不相同
*/
#include <bits/stdc++.h>
using namespace std;

int maxPoints(vector<vector<int>>& points) {
    int n = points.size(), ans = 0;
    for(int i = 0; i < n - 1; i++) {
        // 枚举外层循环每个点作为原点去看相对斜率
        auto& p = points[i];
        unordered_map<double, int> cnt;
        for(int j = i + 1; j < n; j++) {
            auto& q = points[j];
            int dx = q[0] - p[0], dy = q[1] - p[1];
            double k = dx ? 1.0 * dy / dx : numeric_limits<double>::infinity();
            ans = max(ans, ++cnt[k]);
        }
    }
    return ans + 1;
}

int main() {
    vector<vector<int>> points = {{1, 1}, {3, 2}, {5, 3}, {4, 1}, {2, 3}, {1, 4}};
    cout << maxPoints(points) << "\n";
    return 0;
}