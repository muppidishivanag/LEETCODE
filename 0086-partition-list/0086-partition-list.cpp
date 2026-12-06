/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* partition(ListNode* head, int x) {
        ListNode beforeDummy(0);
        ListNode afterDummy(0);
        ListNode* beforeTail = &beforeDummy;
        ListNode* afterTail = &afterDummy;

        ListNode* curr = head;
        while (curr != nullptr) {
            if (curr->val < x) {
                beforeTail->next = curr;
                beforeTail = curr;
            } else {
                afterTail->next = curr;
                afterTail = curr;
            }
            curr = curr->next;
        }

        // Prevent a cycle if the original tail was moved earlier into beforeTail
        afterTail->next = nullptr;

        // Attach the >= x partition after the < x partition
        beforeTail->next = afterDummy.next;

        return beforeDummy.next;
    }
};