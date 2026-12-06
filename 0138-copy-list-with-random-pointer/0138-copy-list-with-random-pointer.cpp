/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* next;
    Node* random;
    
    Node(int _val) {
        val = _val;
        next = NULL;
        random = NULL;
    }
};
*/

class Solution {
public:
    Node* copyRandomList(Node* head) {
        if (head == nullptr) {
            return nullptr;
        }

        // 1. Interweave cloned nodes: A -> A' -> B -> B' -> ...
        Node* curr = head;
        while (curr != nullptr) {
            Node* nextOrig = curr->next;
            Node* copy = new Node(curr->val);
            curr->next = copy;
            copy->next = nextOrig;
            curr = nextOrig;
        }

        // 2. Assign random pointers on each cloned node
        curr = head;
        while (curr != nullptr) {
            if (curr->random != nullptr) {
                curr->next->random = curr->random->next;
            }
            curr = curr->next->next;
        }

        // 3. Detach the cloned list and restore the original list
        Node* copyHead = head->next;
        curr = head;
        while (curr != nullptr) {
            Node* copy = curr->next;
            Node* nextOrig = copy->next;

            curr->next = nextOrig;
            copy->next = (nextOrig != nullptr) ? nextOrig->next : nullptr;

            curr = nextOrig;
        }

        return copyHead;
    }
};