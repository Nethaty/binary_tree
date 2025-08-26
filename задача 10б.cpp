#include <iostream>
#include <fstream>
#include <algorithm>
#include<cmath>
#include <vector>


using namespace std;

class Node {
public:
    Node(long x) : key(x), height(0), count(0), p(0) {}

    Node* right = nullptr;
    Node* left = nullptr;
    long key;
    long height;
    long count;
    long p;
    bool visited = false;

};

class BinaryTree {
public:
    Node* root = nullptr;
    vector<Node*> v1;
    vector<long> v2;
    long p_max = 0;
    bool recorded = false;
    long index = 0;
    long index2 = 0;
    Node* v_ = nullptr;
    


    void insert(long x) {
        Node* parent = nullptr;
        Node* v = root;
        while (v != nullptr) {
            parent = v;
            if (x < v->key) {
                v = v->left;
            }
            else if (x > v->key) {
                v = v->right;
            }
            else return;
        }

        Node* w = new Node(x);
        if (parent == nullptr) {
            root = w;
        }
        else if (x < parent->key) {
            parent->left = w;
        }
        else {
            parent->right = w;
        }
    }

    void PostOrderTraversal(Node* v) {
        if (v == nullptr) return;

        PostOrderTraversal(v->left);
        PostOrderTraversal(v->right);



        if (v->left != nullptr && v->right == nullptr) {
            v->height = v->left->height + 1;
            v->count = v->left->height + 1;
            v->p = v->count;

        }
        else if (v->right != nullptr && v->left == nullptr) {
            v->height = v->right->height + 1;
            v->count = v->right->height + 1;
            v->p = v->count;
        }
        else if (v->right != nullptr && v->left != nullptr) {
            v->height = max(v->left->height, v->right->height) + 1;
            v->count = v->left->height + v->right->height + 2;
            v->p = v->count - 1;

        }
        if (v->p > p_max) {
            p_max = v->p;
            v1.clear();
            v2.clear();
            v1.push_back(v);
            v2.push_back(v->key);
        }
        else if (v->p == p_max) {
            v1.push_back(v);
            v2.push_back(v->key);
        }
    }
    long getIndex(const std::vector<long>& vec, const long& value) {
        auto it = std::find(vec.begin(), vec.end(), value);
        if (it != vec.end()) {
            return distance(vec.begin(), it);
        }
        else {
            return -1;
        }
    }
    

    void PreOrder1(Node* v, vector<long>& result) {

        if (v == nullptr) {
            return;

        }

        result.push_back(v->key);
        if (v->visited) {
            PreOrder1(v->left, result);
            PreOrder1(v->right, result);
        }
        else {
            if (v->left && ((!v->right || v->left->height >= v->right->height) && !v->visited)) {
                PreOrder1(v->left, result);
                
            }
            else if (v->right && !v->visited) {
                PreOrder1(v->right, result);
                
            }
        }
     
        if (!v->left && !v->right && !recorded) {
            
            index = v->key;
            recorded = true;
        }
    }
    long find_1(vector<long>& res1) {


        sort(res1.begin(), res1.end());
        if (res1.size() % 2 == 0) {
            return -1;
        }
        else {
            return res1[(res1.size() - 1) / 2];
        }


    }

    long find_2(vector<long>& res1, vector<long>& res2) {

        long b = index;
        long k = res2[res2.size() - 2];
        long a = res1[0];
        long c = res1[res1.size() - 1];
        if (c + a <= b + k) {
            return find_1(res1);
        }
        else {
            return find_3(res2);

        }
    }
    long find_3(vector<long>& res) {
        long b = index;
        long c = res[getIndex(res, index) - 1];
        long k;
        if (b == res[res.size() - 2]) {
             k = res[0];
        }
        else {
            k = res[res.size() - 2];
        }
        long a = res[res.size() - 1];
        if (b + k > c + a) {
            auto it = std::find(res.begin(), res.end(), b);
            if (it != res.end()) {
                res.erase(it);
            }
            sort(res.begin(), res.end());
            if (res.size() % 2 == 0) {
                return -1;
            }
            else {
                return res[(res.size() - 1) / 2];
            }
        }
        else if (b + k < c + a) {
            res.pop_back();
            sort(res.begin(), res.end());
            if (res.size() % 2 == 0) {
                return -1;
            }
            else {
                return res[(res.size() - 1) / 2];
            }
        }
        else { return -1; }

    }

    void remove(long x) {
        Node* parent = nullptr;
        Node* v = root;
        while (v != nullptr && v->key != x) {
            parent = v;
            if (x < v->key) {
                v = v->left;
            }
            else {
                v = v->right;
            }
        }
        if (v == nullptr) return;

        Node* result = nullptr;
        if (v->left == nullptr && v->right == nullptr) {
            result = nullptr;
        }
        else if (v->left == nullptr) {
            result = v->right;
        }
        else if (v->right == nullptr) {
            result = v->left;
        }
        else {
            Node* v1 = v;
            Node* v1_son = v->right;
            while (v1_son->left != nullptr) {
                v1 = v1_son;
                v1_son = v1_son->left;
            }
            v->key = v1_son->key;

            if (v1->left == v1_son) {
                v1->left = v1_son->right;
            }
            else {
                v1->right = v1_son->right;
            }
            delete v1_son;
            return;
        }
        replace(parent, v, result);
        delete v;
    }

    void PreOrderTraversal(Node* v, ofstream& output) {
        if (v == nullptr) return;
        output << v->key << endl;
        PreOrderTraversal(v->left, output);
        PreOrderTraversal(v->right, output);
    }

private:
    void replace(Node* parent, Node* son, Node* rep) {
        if (parent == nullptr) {
            root = rep;
        }
        else if (parent->left == son) {
            parent->left = rep;
        }
        else if (parent->right == son) {
            parent->right = rep;
        }
    }
};

long findMin(const vector<long>& vector) {
    long min = vector[0];
    for (size_t i = 0;i < vector.size();i++) {
        if (vector[i] < min) {
            min = vector[i];
        }
    }
    return min;
}

long main() {
    BinaryTree t1;
    ifstream input("input.txt");
    ofstream output("output.txt");
    long x;
    while (input >> x) {
        t1.insert(x);
    }
    vector<long>result;
    t1.PostOrderTraversal(t1.root);
    long m = -1;
    for (int i = 0;i < t1.v1.size();i++) {
        cout << t1.v1[i]->key << " ";
    }
  
   
    if ((t1.v1[0]->key < t1.root->key)||(t1.v1[t1.v1.size() - 1]->key != t1.root->key&&t1.v1[0]->key>t1.root->key)) {
        long ind = findMin(t1.v2);
        long ind2 = t1.getIndex(t1.v2, ind);
        t1.v1[ind2]->visited = true;
        t1.PreOrder1(t1.v1[ind2], result);
        m = t1.find_3(result);

    }
    else if (t1.v1[t1.v1.size() - 1]->key == t1.root->key) {

        t1.v1[t1.v1.size() - 1]->visited = true;
        t1.PreOrder1(t1.v1[t1.v1.size() - 1], result);
        for (int i = 0;i < result.size();i++) {
            cout << result[i] << " ";
        }
        cout << endl;
        cout << t1.index << endl;
        cout << result[t1.getIndex(result, t1.index) - 1] << endl;
        t1.v1[t1.v1.size() - 1]->visited = false;
        t1.recorded = false;
       
        if ((!t1.root->left && t1.root->right) && t1.v1[0]->key > t1.root->key) {
           
            t1.v2.pop_back();
            t1.v1.pop_back();
            long ind = findMin(t1.v2);
            long ind2 = t1.getIndex(t1.v2, ind);
            t1.v1[ind2]->visited = true;
            vector<long> result2;
            t1.PreOrder1(t1.v1[ind2], result2);
            m = t1.find_2(result, result2);
        }
        else if ((!t1.root->left && t1.root->right) || (t1.root->left && !t1.root->right)) {
            m = t1.find_1(result);
        }
        else if (t1.root->left && t1.root->right) {
            m = t1.find_3(result);
        }
        else { m = -1; }
    }
    cout << endl;
    cout << m;
    if (m != -1) {
        t1.remove(m);
    }
    t1.PreOrderTraversal(t1.root, output);
    input.close();
    output.close();
}