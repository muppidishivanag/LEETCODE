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
    ListNode* reverseKGroup(ListNode* head, int k) {
        if (head == nullptr || k <= 1) {
            return head;
        }

        ListNode dummy(0, head);
        ListNode* groupPrev = &dummy;

        while (true) {
            // 1. Find the kth node of the current group
            ListNode* kth = groupPrev;
            for (int i = 0; i < k && kth != nullptr; ++i) {
                kth = kth->next;
            }
            if (kth == nullptr) {
                break; // Fewer than k nodes left; keep them as-is
            }

            ListNode* groupNext = kth->next;
            ListNode* oldGroupHead = groupPrev->next;

            // 2. Reverse nodes from oldGroupHead up to kth, linking tail to groupNext
            ListNode* prev = groupNext;
            ListNode* curr = oldGroupHead;
            while (curr != groupNext) {
                ListNode* nextNode = curr->next;
                curr->next = prev;
                prev = curr;
                curr = nextNode;
            }

            // 3. Reconnect previous group to new head, and advance groupPrev to new tail
            groupPrev->next = kth;
            groupPrev = oldGroupHead;
        }

        return dummy.next;
    }
};