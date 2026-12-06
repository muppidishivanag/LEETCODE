#include <unordered_map>

class LRUCache {
private:
    struct Node {
        int key;
        int val;
        Node* prev;
        Node* next;
        Node(int k, int v) : key(k), val(v), prev(nullptr), next(nullptr) {}
    };

    int capacity_;
    Node* head_;
    Node* tail_;
    std::unordered_map<int, Node*> cache_;

    void removeNode(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void insertAfterHead(Node* node) {
        node->prev = head_;
        node->next = head_->next;
        head_->next->prev = node;
        head_->next = node;
    }

    void moveToFront(Node* node) {
        removeNode(node);
        insertAfterHead(node);
    }

    Node* popTail() {
        Node* lru = tail_->prev;
        removeNode(lru);
        return lru;
    }

public:
    LRUCache(int capacity) : capacity_(capacity) {
        head_ = new Node(-1, -1);
        tail_ = new Node(-1, -1);
        head_->next = tail_;
        tail_->prev = head_;
    }

    int get(int key) {
        auto it = cache_.find(key);
        if (it == cache_.end()) {
            return -1;
        }
        Node* node = it->second;
        moveToFront(node);
        return node->val;
    }

    void put(int key, int value) {
        auto it = cache_.find(key);
        if (it != cache_.end()) {
            Node* node = it->second;
            node->val = value;
            moveToFront(node);
            return;
        }

        if (static_cast<int>(cache_.size()) == capacity_) {
            Node* lru = popTail();
            cache_.erase(lru->key);
            delete lru;
        }

        Node* node = new Node(key, value);
        insertAfterHead(node);
        cache_[key] = node;
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */