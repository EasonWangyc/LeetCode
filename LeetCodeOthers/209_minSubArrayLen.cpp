/*
209. 长度最小的子数组

给定一个含有 n 个正整数的数组和一个正整数 target 。

找出该数组中满足其总和大于等于 target 的长度最小的 子数组 [numsl, numsl+1, ..., numsr-1, numsr] ，并返回其长度。如果不存在符合条件的子数组，返回 0 。

1 <= target <= 10^9
1 <= nums.length <= 10^5
1 <= nums[i] <= 10^4
*/
#include <bits/stdc++.h>
using namespace std;

int minSubArrayLen(vector<int>& nums, int target) {
    int n = nums.size();
    int ans = n + 1, sum = 0, left = 0;
    for(int right = 0; right < n; right++) {
        sum += nums[right];
        while(sum - nums[left] >= target) {
            sum -= nums[left];
            left++;
        }
        if(sum >= target) ans = min(ans, right - left + 1);
    }
    return ans <= n ? ans : 0;
}

int main() {
    int target = 7;
    vector<int> nums = {2, 3, 1, 2, 4, 3};
    cout << minSubArrayLen(nums, target) << "\n";
    return 0;
}