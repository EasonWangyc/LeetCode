/*
179. 最大数
中等

给定一组非负整数 nums，重新排列每个数的顺序（每个数不可拆分）使之组成一个最大的整数。

注意：输出结果可能非常大，所以你需要返回一个字符串而不是整数。

1 <= nums.length <= 100
0 <= nums[i] <= 10^9
*/
#include<bits/stdc++.h>
using namespace std;

string largestNumber(vector<int>& nums) {
    vector<string> strs;
    strs.reserve(nums.size());
    for(int num : nums) strs.push_back(to_string(num));
    // lambda表达式+贪心
    sort(strs.begin(), strs.end(), [](const string& a, const string& b) {
        return a + b > b + a;
    });
    // 处理前导0
    if(strs[0] == "0") return "0";
    string ans;
    for(const string& str : strs) ans += str;
    return ans;
}

int main() {
    vector<int> nums = {3, 30, 34, 5, 9};
    cout << largestNumber(nums) << "\n";
    return 0;
}