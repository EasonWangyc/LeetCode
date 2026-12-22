/*
147. 对链表进行插入排序

给定单个链表的头 head ，使用 插入排序 对链表进行排序，并返回 排序后链表的头 。

插入排序 算法的步骤:

插入排序是迭代的，每次只移动一个元素，直到所有元素可以形成一个有序的输出列表。
每次迭代中，插入排序只从输入数据中移除一个待排序的元素，找到它在序列中适当的位置，并将其插入。
重复直到所有输入数据插入完为止。
下面是插入排序算法的一个图形示例。部分排序的列表(黑色)最初只包含列表中的第一个元素。每次迭代时，从输入数据中删除一个元素(红色)，并就地插入已排序的列表中。

对链表进行插入排序。
*/
#include<bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int _val) : val(_val), next(nullptr) {}
    ListNode(int _val , ListNode* _next) : val(_val), next(_next) {}
};

ListNode* insertionSortList(ListNode* head) {
    if(!head) return nullptr;
    ListNode* dummy = new ListNode(0);
    ListNode* cur = head;
    ListNode* pre = dummy;
    while(cur) {
        while(pre->next && pre->next->val < cur->val) pre = pre->next;
        ListNode* next = cur->next;
        cur->next = pre->next;
        pre->next = cur;
        pre = dummy;
        cur = next;
    }
    return dummy->next;
}

int main() {
    ListNode* head = new ListNode(-1);
    head->next = new ListNode(5);
    head->next->next = new ListNode(3);
    head->next->next->next = new ListNode(4);
    head->next->next->next->next = new ListNode(0);
    ListNode* cur = insertionSortList(head);
    while(cur) {
        cout << cur->val << " ";
        cur = cur->next;
    }
    cout << "\n";
    return 0;
}