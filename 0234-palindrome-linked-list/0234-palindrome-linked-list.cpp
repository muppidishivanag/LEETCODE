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
    ListNode* reverseList(ListNode* head) {
        ListNode* prev = nullptr;
        ListNode* curr = head;
        while (curr != nullptr) {
            ListNode* nextNode = curr->next;
            curr->next = prev;
            prev = curr;
            curr = nextNode;
        }
        return prev;
    }

public:
    bool isPalindrome(ListNode* head) {
        if (head == nullptr || head->next == nullptr) {
            return true;
        }

        // 1. Find the start of the second half using slow/fast pointers
        ListNode* slow = head;
        ListNode* fast = head;
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }

        // For odd length, fast != nullptr means slow is at the exact middle node
        if (fast != nullptr) {
            slow = slow->next;
        }

        // 2. Reverse the second half in place
        ListNode* secondHalf = reverseList(slow);

        // 3. Compare first half and reversed second half
        ListNode* first = head;
        ListNode* second = secondHalf;
        bool isPal = true;
        while (second != nullptr) {
            if (first->val != second->val) {
                isPal = false;
                break;
            }
            first = first->next;
            second = second->next;
        }

        // Optional: restore the second half if the caller expects the list intact
        reverseList(secondHalf);

        return isPal;
    }
};