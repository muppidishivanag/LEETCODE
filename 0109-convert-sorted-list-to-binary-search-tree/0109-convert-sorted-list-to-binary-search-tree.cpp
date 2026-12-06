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
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
private:
    ListNode* curr = nullptr;

    int getLength(ListNode* head) {
        int len = 0;
        while (head != nullptr) {
            ++len;
            head = head->next;
        }
        return len;
    }

    TreeNode* buildBST(int size) {
        if (size <= 0) {
            return nullptr;
        }

        int leftSize = size / 2;
        TreeNode* leftChild = buildBST(leftSize);

        TreeNode* root = new TreeNode(curr->val);
        curr = curr->next;

        int rightSize = size - leftSize - 1;
        TreeNode* rightChild = buildBST(rightSize);

        root->left = leftChild;
        root->right = rightChild;
        return root;
    }

public:
    TreeNode* sortedListToBST(ListNode* head) {
        curr = head;
        int n = getLength(head);
        return buildBST(n);
    }
};