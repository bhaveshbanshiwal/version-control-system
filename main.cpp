#include <iostream>
#include <string>
#include <vector>
#include <ctime>

using namespace std;

struct TreeNode {
    int version_id;
    string content;
    string message;
    time_t created_timestamp;
    time_t snapshot_timestamp;
    TreeNode* parent;
    vector<TreeNode*> children;
};

struct HashNode {
    int key;
    TreeNode* val;
    HashNode* next;
};
class HashMap {
    HashNode** table;
    int capacity;
public:
    HashMap() {
        capacity = 10007;
        table = new HashNode*[capacity];
        for(int i=0; i<capacity; i++) table[i] = nullptr;
    }
    void put(int key, TreeNode* val) {
        int idx = key % capacity;
        HashNode* curr = table[idx];
        while(curr) {
            if(curr->key == key) { curr->val = val; return; }
            curr = curr->next;
        }
        table[idx] = new HashNode{key, val, table[idx]};
    }
    TreeNode* get(int key) {
        int idx = key % capacity;
        HashNode* curr = table[idx];
        while(curr) {
            if(curr->key == key) return curr->val;
            curr = curr->next;
        }
        return nullptr;
    }
};
