#include <iostream>
#include <string>
using namespace std;

class KeyValuePair {
private:
    string key;
    string value;
public:
    KeyValuePair(string k, string v) : key(k), value(v) {}
    string getKey() const { return key; }
    string getValue() const { return value; }
    void setValue(string v) { value = v; }

    bool operator<(const KeyValuePair& other) const {
        return key < other.key;
    }
    bool operator>(const KeyValuePair& other) const {
        return key > other.key;
    }
    bool operator==(const KeyValuePair& other) const {
        return key == other.key;
    }
    bool operator <=(const KeyValuePair& other) const {
        return key <= other.key;
    }
    bool operator >=(const KeyValuePair& other) const {
        return key >= other.key;
    }
};
template <typename T>
class SplayTree {
    private:
        struct Node {
            T data;
            Node* left;
            Node* right;
            Node(T d) : data(d), left(nullptr), right(nullptr) {}
        };
        Node* root = nullptr;

        //Right rotation
        Node* rightRotate(Node* node) {
            Node* newRoot = node->left;
            node->left = newRoot->right;
            newRoot->right = node;
            return newRoot;
        }
        //Left rotation
        Node* leftRotate(Node* node) {
            Node* newRoot = node->right;
            node->right = newRoot->left;
            newRoot->left = node;
            return newRoot;
        }
        Node* splay (Node* node, const T& key){
            if (node ==nullptr || node->data == key) {
                return node;
            }
            if (key< node->data){
                if (node->left == nullptr) {
                    return node;
                }
                if (key < node->left->data) {
                    node->left->left = splay(node->left->left, key);
                    node = rightRotate(node);
                } else if (key > node->left->data) {
                    node->left->right = splay(node->left->right, key);
                    if (node->left->right != nullptr) {
                        node->left = leftRotate(node->left);
                    }
                }
                return (node->left == nullptr) ? node : rightRotate(node);
            } else {
                if (node->right == nullptr) {
                    return node;
                }
                if (key > node->right->data) {
                    node->right->right = splay(node->right->right, key);
                    node = leftRotate(node);
                } else if (key < node->right->data) {
                    node->right->left = splay(node->right->left, key);
                    if (node->right->left != nullptr) {
                        node->right = rightRotate(node->right);
                    }
                }
                return (node->right == nullptr) ? node : leftRotate(node);
            }
        }
        void destroy(Node* node){
            if (node == nullptr) {
                return;
            }
            destroy(node->left);
            destroy(node->right);
            delete node;
        }
    public:
        SplayTree() = default;
        ~SplayTree() {
            destroy(root);
        }
        SplayTree(const SplayTree&) = delete;
        SplayTree& operator=(const SplayTree&) = delete;
        void insert(const T& value){
            if (root ==nullptr) {
                root = new Node(value);
                return;
            }
            root = splay(root, value);
            if (root->data == value) {
                root->data = value;
                return;
            }
            Node* newNode = new Node(value);
            if (value < root->data) {
                newNode->right = root;
                newNode->left = root->left;
                root->left = nullptr;
            } else {
                newNode->left = root;
                newNode->right = root->right;
                root->right = nullptr;
            }
            root = newNode;
        }
        T* find(const T& key){
            if (root == nullptr) {
                return nullptr;
            }
            root = splay(root, key);
            if (root->data == key) {
                return &(root->data);
            }
            return nullptr;
        }

        bool remove(const T& key){
            if (root == nullptr){
                return false;
            }
            root = splay(root, key);
            if (!(root->data == key)){
                return false;
            }
            Node* oldRoot = root;
            if (root->left == nullptr){
                root = root->right;
            }else{
                Node* rightSubtree = root->right;
                root = splay(root->left, key);
                root->right = rightSubtree;
            }
            delete oldRoot;
            return true;
        }
};

class TreeMap {
private:
    SplayTree<KeyValuePair> tree;
public:
    TreeMap() : tree() {}
    void insert(const string& key,const string& value){
        KeyValuePair kvp(key, value);
        tree.insert(kvp);
    }
    string get(const string& key){
        KeyValuePair searchKey(key,"");
        KeyValuePair* result = tree.find(searchKey);
        if (result == nullptr) {
            return "";
        }
        return result->getValue();
    }
    bool deleteKey(const string& key){
        KeyValuePair searchKey(key,"");
        return tree.remove(searchKey);
    }
};
