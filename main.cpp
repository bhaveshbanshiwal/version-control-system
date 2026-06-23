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

FileHashMap fileSystem;

void createFile(string name) {
    if(fileSystem.get(name) != nullptr) return;
    File* f = new File();
    f->name = name;
    f->total_versions = 1;
    time_t now = time(nullptr);
    f->last_modified = now;
    TreeNode* root = new TreeNode();
    root->version_id = 0;
    root->content = "";
    root->message = "Initial snapshot";
    root->created_timestamp = now;
    root->snapshot_timestamp = now;
    root->parent = nullptr;
    f->root = root;
    f->active_version = root;
    f->version_map.put(0, root);
    fileSystem.put(name, f);
}

void readFile(string name) {
    File* f = fileSystem.get(name);
    if(!f) return;
    cout << f->active_version->content << "\n";
}

void insertFile(string name, string content) {
    File* f = fileSystem.get(name);
    if(!f) return;
    time_t now = time(nullptr);
    f->last_modified = now;
    if(f->active_version->message != "") {
        TreeNode* nv = new TreeNode();
        nv->version_id = f->total_versions++;
        nv->content = f->active_version->content + content;
        nv->message = "";
        nv->created_timestamp = now;
        nv->snapshot_timestamp = 0;
        nv->parent = f->active_version;
        f->active_version->children.push_back(nv);
        f->active_version = nv;
        f->version_map.put(nv->version_id, nv);
    } else {
        f->active_version->content += content;
    }
}

void updateFile(string name, string content) {
    File* f = fileSystem.get(name);
    if(!f) return;
    time_t now = time(nullptr);
    f->last_modified = now;
    if(f->active_version->message != "") {
        TreeNode* nv = new TreeNode();
        nv->version_id = f->total_versions++;
        nv->content = content;
        nv->message = "";
        nv->created_timestamp = now;
        nv->snapshot_timestamp = 0;
        nv->parent = f->active_version;
        f->active_version->children.push_back(nv);
        f->active_version = nv;
        f->version_map.put(nv->version_id, nv);
    } else {
        f->active_version->content = content;
    }
}

void snapshotFile(string name, string message) {
    File* f = fileSystem.get(name);
    if(!f) return;
    if(f->active_version->message != "") return;
    f->active_version->message = message;
    f->active_version->snapshot_timestamp = time(nullptr);
}

void rollbackFile(string name, int versionId) {
    File* f = fileSystem.get(name);
    if(!f) return;
    if(versionId == -1) {
        if(f->active_version->parent) {
            f->active_version = f->active_version->parent;
        }
    } else {
        TreeNode* target = f->version_map.get(versionId);
        if(target) {
            f->active_version = target;
        }
    }
}

void historyFile(string name) {
    File* f = fileSystem.get(name);
    if(!f) return;
    for(int i=0; i<f->total_versions; i++) {
        TreeNode* v = f->version_map.get(i);
        if(v && v->message != "") {
            cout << v->version_id << " " << v->snapshot_timestamp << " " << v->message << "\n";
        }
    }
}

void recentFiles() {
    vector<File*> files = fileSystem.getAllFiles();
    MaxHeap heap(0);
    for(File* f : files) heap.push(f);
    while(!heap.empty()) {
        File* f = heap.pop();
        cout << f->name << "\n";
    }
}

void biggestTrees() {
    vector<File*> files = fileSystem.getAllFiles();
    MaxHeap heap(1);
    for(File* f : files) heap.push(f);
    while(!heap.empty()) {
        File* f = heap.pop();
        cout << f->name << "\n";
    }
}

int main() {
    string line;
    while(getline(cin, line)) {
        if(line.empty()) continue;
        int space1 = line.find(' ');
        string cmd = line.substr(0, space1);
        if(cmd == "CREATE") {
            createFile(line.substr(space1 + 1));
        } else if(cmd == "READ") {
            readFile(line.substr(space1 + 1));
        } else if(cmd == "INSERT") {
            int space2 = line.find(' ', space1 + 1);
            string name = line.substr(space1 + 1, space2 - space1 - 1);
            string content = line.substr(space2 + 1);
            insertFile(name, content);
        } else if(cmd == "UPDATE") {
            int space2 = line.find(' ', space1 + 1);
            string name = line.substr(space1 + 1, space2 - space1 - 1);
            string content = line.substr(space2 + 1);
            updateFile(name, content);
        } else if(cmd == "SNAPSHOT") {
            int space2 = line.find(' ', space1 + 1);
            string name = line.substr(space1 + 1, space2 - space1 - 1);
            string msg = line.substr(space2 + 1);
            snapshotFile(name, msg);
        } else if(cmd == "ROLLBACK") {
            if(space1 == string::npos) continue;
            int space2 = line.find(' ', space1 + 1);
            if(space2 == string::npos) {
                rollbackFile(line.substr(space1 + 1), -1);
            } else {
                string name = line.substr(space1 + 1, space2 - space1 - 1);
                int vid = stoi(line.substr(space2 + 1));
                rollbackFile(name, vid);
            }
        } else if(cmd == "HISTORY") {
            historyFile(line.substr(space1 + 1));
        } else if(cmd == "RECENT_FILES") {
            recentFiles();
        } else if(cmd == "BIGGEST_TREES") {
            biggestTrees();
        }
    }
    return 0;
}
