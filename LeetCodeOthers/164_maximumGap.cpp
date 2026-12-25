/*
164. 最大间距

给定一个无序的数组 nums，返回 数组在排序之后，相邻元素之间最大的差值 。如果数组元素个数小于 2，则返回 0 。

您必须编写一个在「线性时间」内运行并使用「线性额外空间」的算法。

1 <= nums.length <= 10^5
0 <= nums[i] <= 10^9
*/
#include<bits/stdc++.h>
using namespace std;

int maximumGap(vector<int>& nums) {
    int n = nums.size();
    if(n <= 1) return 0;
    int minVal = nums[0], maxVal = nums[0];
    for(int num : nums) {
        minVal = min(minVal, num);
        maxVal = max(maxVal, num);
    }
    // 桶排序，最小值和最大值之间切n-1刀，则间隔至少为d=max(1,(最大值-最小值)/n-1取整)，将间隔小于d的元素分到一组中，则最大间隔必在组间得到
    if(minVal == maxVal) return 0;
    int d = max(1, (maxVal - minVal) / (n - 1));
    int bucketCnt = (maxVal - minVal) / d + 1;
    vector<int> minB(bucketCnt, INT_MAX);
    vector<int> maxB(bucketCnt, INT_MIN);
    // 每个桶维护最大值和最小值
    for(int num : nums) {
        int idx = (num - minVal) / d;
        minB[idx] = min(minB[idx], num);
        maxB[idx] = max(maxB[idx], num);
    }
    int ans = 0;
    int prevMax = minVal;
    for(int i = 0; i < bucketCnt; i++) {
        if(minB[i] == INT_MAX) continue;
        ans = max(ans, minB[i] - prevMax);
        prevMax = maxB[i];
    }
    return ans;
}

int main() {
    vector<int> nums = {3, 6, 9, 1};
    cout << maximumGap(nums) << "\n";
    return 0;
}