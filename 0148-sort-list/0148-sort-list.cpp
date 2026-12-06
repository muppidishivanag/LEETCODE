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
private:
    int getLength(ListNode* head) {
        int len = 0;
        while (head != nullptr) {
            ++len;
            head = head->next;
        }
        return len;
    }

    // Splits up to `count` nodes from `head`, returns the split head,
    // and advances `head` to the first node after the split segment.
    ListNode* split(ListNode*& head, int count) {
        ListNode* segmentHead = head;
        ListNode* prev = nullptr;

        for (int i = 0; i < count && head != nullptr; ++i) {
            prev = head;
            head = head->next;
        }

        if (prev != nullptr) {
            prev->next = nullptr;
        }
        return segmentHead;
    }

    // Merges sorted lists `l1` and `l2` after `prevTail` and returns the new tail.
    ListNode* mergeAfter(ListNode* l1, ListNode* l2, ListNode* prevTail) {
        ListNode* tail = prevTail;

        while (l1 != nullptr && l2 != nullptr) {
            if (l1->val <= l2->val) {
                tail->next = l1;
                l1 = l1->next;
            } else {
                tail->next = l2;
                l2 = l2->next;
            }
            tail = tail->next;
        }

        tail->next = (l1 != nullptr) ? l1 : l2;
        while (tail->next != nullptr) {
            tail = tail->next;
        }

        return tail;
    }

public:
    ListNode* sortList(ListNode* head) {
        int n = getLength(head);
        if (n < 2) {
            return head;
        }

        ListNode dummy(0, head);

        for (int step = 1; step < n; step <<= 1) {
            ListNode* prevTail = &dummy;
            ListNode* curr = dummy.next;

            while (curr != nullptr) {
                ListNode* left = split(curr, step);
                ListNode* right = split(curr, step);
                prevTail = mergeAfter(left, right, prevTail);
            }
        }

        return dummy.next;
    }
};