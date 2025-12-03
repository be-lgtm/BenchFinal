#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <unordered_set>
#include <map>
#include <string>
#include <cstdlib>
#include <ctime>
#include <chrono>

using namespace std;


// ==================================================================
// 1) TIMER SIMPLE POUR REMPLACER Clock.hxx
// ==================================================================
class Timer {
    chrono::high_resolution_clock::time_point startT, endT;
public:
    void start() { startT = chrono::high_resolution_clock::now(); }
    void stop()  { endT = chrono::high_resolution_clock::now(); }

    string elapsed(const string& msg) {
        double ms = chrono::duration<double, milli>(endT - startT).count();
        return msg + to_string(ms) + " ms\n";
    }
};


// ==================================================================
// 2) ARBRE BINAIRE SIMPLE POUR REMPLACER Arbre.hxx
// ==================================================================
template<typename T>
class BinaryTree {
private:
    struct Node {
        int key;
        T value;
        Node* left;
        Node* right;
        Node(int k, T v) : key(k), value(v), left(nullptr), right(nullptr) {}
    };

    Node* root = nullptr;

    Node* insert(Node* r, int key, T value) {
        if (!r) return new Node(key, value);
        if (key < r->key) r->left  = insert(r->left, key, value);
        else              r->right = insert(r->right, key, value);
        return r;
    }

    bool find(Node* r, int key) {
        if (!r) return false;
        if (key == r->key) return true;
        if (key < r->key)  return find(r->left, key);
        return find(r->right, key);
    }

    Node* minValue(Node* r) {
        while (r->left) r = r->left;
        return r;
    }

    Node* removeNode(Node* r, int key) {
        if (!r) return nullptr;

        if (key < r->key) r->left = removeNode(r->left, key);
        else if (key > r->key) r->right = removeNode(r->right, key);
        else {
            if (!r->left)  { Node* t = r->right; delete r; return t; }
            if (!r->right) { Node* t = r->left;  delete r; return t; }

            Node* temp = minValue(r->right);
            r->key = temp->key;
            r->value = temp->value;
            r->right = removeNode(r->right, temp->key);
        }
        return r;
    }

public:
    void insert(int k, T v) { root = insert(root, k, v); }
    bool search(int k)      { return find(root, k); }
    void removeKey(int k)   { root = removeNode(root, k); }
};


// ==================================================================
// PROGRAMME PRINCIPAL
// ==================================================================
int main()
{
    const size_t COUNT = 100000;  // mets 100k pour tester facilement

    srand(static_cast<unsigned>(time(nullptr)));
    Timer timer;

    // --------------------------------------
    // LECTURE DU FICHIER
    // --------------------------------------
    ifstream inputFile("wordsFile.txt");

    if (!inputFile.is_open()) {
        cout << "❌ Impossible d'ouvrir wordsFile.txt\n";
        return 1;
    }

    vector<string> words;
    words.reserve(COUNT);

    string word;
    while (words.size() < COUNT && inputFile >> word)
        words.push_back(word);

    inputFile.close();

    if (words.empty()) {
        cout << "❌ Le fichier est vide.\n";
        return 1;
    }

    size_t realCount = words.size();

    // --------------------------------------
    // CALCUL DU NOMBRE DE CARACTÈRES
    // --------------------------------------
    size_t totalChars = 0;
    for (const string& w : words) {
        totalChars += w.length();
    }

    cout << "" << totalChars << " caracteres charges.\n\n";

    // --------------------------------------
    // GÉNÉRATION DES CLÉS
    // --------------------------------------
    vector<int> keys(realCount);
    for (size_t i = 0; i < realCount; ++i)
        keys[i] = rand() % 1000000;

    int testKey = keys[realCount / 2];
    int delKey  = keys[realCount / 3];


    // ==================================================================
    // TEST 1 : set (remplace RedBlackTree perso)
    // ==================================================================
    cout << "===== TEST 1 : std::set<int> =====\n";

    set<int> rb;

    timer.start();
    for (int k : keys) rb.insert(k);
    timer.stop();
    cout << timer.elapsed("Insertion : ");

    timer.start();
    rb.find(testKey);
    timer.stop();
    cout << timer.elapsed("Recherche : ");

    timer.start();
    rb.erase(delKey);
    timer.stop();
    cout << timer.elapsed("Suppression : ");


    // ==================================================================
    // TEST 2 : unordered_set
    // ==================================================================
    cout << "\n===== TEST 2 : std::unordered_set<int> =====\n";

    unordered_set<int> us;

    timer.start();
    for (int k : keys) us.insert(k);
    timer.stop();
    cout << timer.elapsed("Insertion : ");

    timer.start();
    us.find(testKey);
    timer.stop();
    cout << timer.elapsed("Recherche : ");

    timer.start();
    us.erase(delKey);
    timer.stop();
    cout << timer.elapsed("Suppression : ");


    // ==================================================================
    // TEST 3 : map
    // ==================================================================
    cout << "\n===== TEST 3 : std::map<int, string> =====\n";

    map<int, string> mp;

    timer.start();
    for (size_t i = 0; i < realCount; ++i)
        mp.emplace(keys[i], words[i]);
    timer.stop();
    cout << timer.elapsed("Insertion : ");

    timer.start();
    mp.find(testKey);
    timer.stop();
    cout << timer.elapsed("Recherche : ");

    timer.start();
    mp.erase(delKey);
    timer.stop();
    cout << timer.elapsed("Suppression : ");


    // ==================================================================
    // TEST 4 : Arbre Binaire Simpliﬁé
    // ==================================================================
    cout << "\n===== TEST 4 : Arbre Binaire (simple) =====\n";

    BinaryTree<string> bt;

    timer.start();
    for (size_t i = 0; i < realCount; ++i)
        bt.insert(keys[i], words[i]);
    timer.stop();
    cout << timer.elapsed("Insertion : ");

    timer.start();
    bt.search(testKey);
    timer.stop();
    cout << timer.elapsed("Recherche : ");

    timer.start();
    bt.removeKey(delKey);
    timer.stop();
    cout << timer.elapsed("Suppression : ");


    // ==================================================================
    // FIN
    // ==================================================================
    cout << "\n=== FIN DU TEST ===\n";

    return 0;
}
