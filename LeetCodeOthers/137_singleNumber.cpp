/*
137. 只出现一次的数字Ⅱ

给你一个整数数组 nums ，除某个元素仅出现 一次 外，其余每个元素都恰出现 三次 。请你找出并返回那个只出现了一次的元素。

你必须设计并实现线性时间复杂度的算法且使用常数级空间来解决此问题。

1 <= nums.length <= 3*10^4
-2^31 <= nums[i] <= 2^31 - 1
*/
#include <bits/stdc++.h>
using namespace std;

// 转换成二进制考虑，对于所有出现3次的数，在某一位上1的个数必定是3的倍数，累加后如果该位模3不为0则说明目标数的该位为1
int singleNumber(vector<int>& nums) {
    unsigned int ans = 0;
    for(int i = 0; i < 32; i++) {
        int cnt = 0;
        for(int num : nums) cnt += (unsigned int)(num >> i) & 1U; // 右移i位与1做与运算来得到该位是否为1
        if(cnt % 3 != 0) ans |= (1U << i); // 按位或赋值
    }
    return ans;
}

int main() {
    vector<int> nums = {0, 1, 0, 1, 0, 1, 99};
    cout << singleNumber(nums)  << "\n";
    return 0;
}