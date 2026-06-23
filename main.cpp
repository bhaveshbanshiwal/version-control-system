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

struct File {
    string name;
    TreeNode* root;
    TreeNode* active_version;
    HashMap version_map;
    int total_versions;
    time_t last_modified;
};
struct FileHashNode {
    string key;
    File* val;
    FileHashNode* next;
};
class FileHashMap {
    FileHashNode** table;
    int capacity;
    int hashFunc(const string& s) {
        unsigned long hash = 5381;
        for(char c : s) hash = ((hash << 5) + hash) + c;
        return hash % capacity;
    }
public:
    FileHashMap() {
        capacity = 10007;
        table = new FileHashNode*[capacity];
        for(int i=0; i<capacity; i++) table[i] = nullptr;
    }
    void put(string key, File* val) {
        int idx = hashFunc(key);
        FileHashNode* curr = table[idx];
        while(curr) {
            if(curr->key == key) { curr->val = val; return; }
            curr = curr->next;
        }
        table[idx] = new FileHashNode{key, val, table[idx]};
    }
    File* get(string key) {
        int idx = hashFunc(key);
        FileHashNode* curr = table[idx];
        while(curr) {
            if(curr->key == key) return curr->val;
            curr = curr->next;
        }
        return nullptr;
    }
    vector<File*> getAllFiles() {
        vector<File*> res;
        for(int i=0; i<capacity; i++) {
            FileHashNode* curr = table[i];
            while(curr) { res.push_back(curr->val); curr = curr->next; }
        }
        return res;
    }
};

class MaxHeap {
    vector<File*> heap;
    int type;
    void heapifyUp(int idx) {
        if(idx == 0) return;
        int p = (idx - 1) / 2;
        if(compare(heap[idx], heap[p])) {
            swap(heap[idx], heap[p]);
            heapifyUp(p);
        }
    }
    void heapifyDown(int idx) {
        int l = 2 * idx + 1;
        int r = 2 * idx + 2;
        int largest = idx;
        if(l < heap.size() && compare(heap[l], heap[largest])) largest = l;
        if(r < heap.size() && compare(heap[r], heap[largest])) largest = r;
        if(largest != idx) {
            swap(heap[idx], heap[largest]);
            heapifyDown(largest);
        }
    }
    bool compare(File* a, File* b) {
        if(type == 0) {
            if(a->last_modified != b->last_modified) return a->last_modified > b->last_modified;
            return a->name < b->name;
        } else {
            if(a->total_versions != b->total_versions) return a->total_versions > b->total_versions;
            return a->name < b->name;
        }
    }
public:
    MaxHeap(int t) : type(t) {}
    void push(File* f) {
        heap.push_back(f);
        heapifyUp(heap.size() - 1);
    }
    File* pop() {
        if(heap.empty()) return nullptr;
        File* res = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        heapifyDown(0);
        return res;
    }
    bool empty() { return heap.empty(); }
};
