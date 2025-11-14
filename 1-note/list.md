# list

## foreach

遍历链表的快捷写法

```cpp
for(auto cur = head; cur->next; cur = cur->next){
  //code here
}
```

```cpp
auto p = head;
while(p!=nullptr){
  //code here
  p = p->next;
}
```

```cpp
class Solution {
  public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        // 模拟大数加法
        ListNode dump;
        ListNode* cur = &dump;
        int carry = 0;
        while (l1 || l2 || carry) {
            if (l1) {
                carry += l1->val;
                l1 = l1->next;
            }
            if (l2) {
                carry += l2->val;
                l2 = l2->next;
            }
            cur = cur->next = new ListNode(carry % 10);
            carry /= 10;
        }
        return dump.next;
    }
};
```
