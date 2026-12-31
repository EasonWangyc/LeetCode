/*
202. 快乐数

编写一个算法来判断一个数 n 是不是快乐数。

「快乐数」 定义为：

对于一个正整数，每一次将该数替换为它每个位置上的数字的平方和。
然后重复这个过程直到这个数变为 1，也可能是 无限循环 但始终变不到 1。
如果这个过程 结果为 1，那么这个数就是快乐数。
如果 n 是 快乐数 就返回 true ；不是，则返回 false 。
*/
#include <bits/stdc++.h>
using namespace std;

int getNext(int n) {
    int next = 0;
    while(n) {
        int d = n % 10;
        next += d * d;
        n /= 10;
    }
    return next;
}

bool isHappy(int n) {
    // 本质判断链表是否有环
    int slow = n;
    int fast = getNext(n);
    while(fast != 1 && slow != fast) {
        slow = getNext(slow);
        fast = getNext(getNext(fast));
    }
    return fast == 1;
}

int main() {
    cout << boolalpha << isHappy(19) << "\n";
    return 0;
}