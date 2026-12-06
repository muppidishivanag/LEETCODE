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
    ListNode* reverseBetween(ListNode* head, int left, int right) {
        if (head == nullptr || left == right) {
            return head;
        }

        ListNode dummy(0, head);
        ListNode* prev = &dummy;

        // 1. Move prev to position (left - 1)
        for (int i = 1; i < left; ++i) {
            prev = prev->next;
        }

        // start is the node at position left; it will become the tail of the reversed sublist
        ListNode* start = prev->next;

        // 2. Splice (right - left) nodes one by one right after prev
        for (int i = 0; i < right - left; ++i) {
            ListNode* curr = start->next;
            start->next = curr->next;
            curr->next = prev->next;
            prev->next = curr;
        }

        return dummy.next;
    }
};