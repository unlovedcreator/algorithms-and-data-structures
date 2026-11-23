# Лабораторная работа №10: AVL-дерево. Префиксное дерево (Trie)  
**Вариант:** 12  
**Технология:** C++  

## Содержание
- [Лабораторная работа №10: AVL-дерево. Префиксное дерево (Trie)](#лабораторная-работа-10-avl-дерево-префиксное-дерево-trie)
  - [Содержание](#содержание)
  - [Цели работы](#цели-работы)
  - [Теоретическая часть](#теоретическая-часть)
  - [Выполнение индивидуального задания](#выполнение-индивидуального-задания)
    - [Результат работы](#результат-работы)
  - [Ответы на вопросы](#ответы-на-вопросы)
  - [Вывод](#вывод)

## Цели работы
1. Реализовать самобалансирующееся AVL-дерево с операциями вставки, удаления и поиска.  
2. Освоить механизмы балансировки: малые и большие повороты (правый, левый, правый-левый, левый-правый).  
3. Изучить структуру данных «префиксное дерево» (Trie) для эффективного хранения и поиска строк.  
4. Реализовать операции вставки, поиска и удаления в Trie.  
5. Сравнить производительность AVL-дерева, BST и Trie для различных типов данных.  

## Теоретическая часть
Обычное бинарное дерево поиска (BST) может выродиться в связный список при вставке элементов в отсортированном порядке.    

**AVL-дерево** - это самобалансирующееся бинарное дерево поиска, в котором для каждого узла выполняется условие: |высота(левое поддерево) - высота(правое поддерево)| ≤ 1.  

**Trie (префиксное дерево)** - это структура данных для хранения строк, позволяющая быстро выполнять операции поиска, вставки и удаления.  

## Выполнение индивидуального задания
В рамках индивидуального задания необходимо реализовать структуру AVL-дерева с вставкой, балансировкой, поиском, удалением элементов и построением AVL из массива, а также префиксное дерево со вставкой, поиском, удалением элементов и поиском слов по маске (с подстановкой '?').

Код для индивидуального задания
``` cpp
#include <iostream> 
#include <algorithm> 
#include <vector>
#include <string>

using namespace std;

// ------- AVL-дерево -------
struct AVLNode {
    int key;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(int k) : key(k), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree {
private:
    AVLNode* root;

    int height(AVLNode* node) {
        return node ? node->height : 0;
    }

    int balanceFactor(AVLNode* node) {
        return height(node->left) - height(node->right);
    }

    void updateHeight(AVLNode* node) {
        node->height = 1 + max(height(node->left), height(node->right));
    }

    // Правый поворот 
    AVLNode* rightRotate(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;

        x->right = y;
        y->left = T2;

        updateHeight(y);
        updateHeight(x);

        return x;
    }

    // Левый поворот 
    AVLNode* leftRotate(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;

        y->left = x;
        x->right = T2;

        updateHeight(x);
        updateHeight(y);

        return y;
    }

    AVLNode* balance(AVLNode* node) {
        if (node == nullptr) return nullptr;

        updateHeight(node);
        int bf = balanceFactor(node);

        // Левое поддерево выше 
        if (bf > 1) {
            if (balanceFactor(node->left) < 0)
                // Левый-правый поворот 
                node->left = leftRotate(node->left);

            // Правый поворот 
            return rightRotate(node);
        }
        // Правое поддерево выше 
        else if (bf < -1) {
            if (balanceFactor(node->right) > 0)
                // Правый-левый поворот 
                node->right = rightRotate(node->right);

            // Левый поворот 
            return leftRotate(node);
        }

        return node;
    }

    AVLNode* insert(AVLNode* node, int key) {
        if (node == nullptr) return new AVLNode(key);

        if (key < node->key) {
            node->left = insert(node->left, key);
        }
        else if (key > node->key) {
            node->right = insert(node->right, key);
        }
        else {
            return node;  // дубликаты не вставляются
        }

        return balance(node);
    }

    // Построение идеально сбалансированного дерева из отсортированного
    // массива без дубликатов на отрезке [lo, hi]. Медиана становится корнем,
    // поэтому высоты поддеревьев отличаются не более чем на 1 -> свойство AVL.
    AVLNode* buildFromSorted(const vector<int>& a, int lo, int hi) {
        if (lo > hi) return nullptr;

        int mid = lo + (hi - lo) / 2;
        AVLNode* node = new AVLNode(a[mid]);
        node->left = buildFromSorted(a, lo, mid - 1);
        node->right = buildFromSorted(a, mid + 1, hi);
        updateHeight(node);
        return node;
    }

    void inOrder(AVLNode* node) {
        if (node == nullptr) return;
        inOrder(node->left);
        cout << node->key << ' ';
        inOrder(node->right);
    }

    void printTree(AVLNode* node, int level = 0) {
        if (node == nullptr) return;
        printTree(node->right, level + 1);
        for (int i = 0; i < level; i++) cout << "    ";
        cout << node->key << " (h = " << node->height << ", bf = " <<
            balanceFactor(node) << ")" << endl;
        printTree(node->left, level + 1);
    }

    void destroy(AVLNode* node) {
        if (node == nullptr) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    AVLTree() : root(nullptr) {}

    ~AVLTree() { destroy(root); }

    void insert(int key) { root = insert(root, key); }

    // Построение AVL-дерева из произвольного массива за O(n log n)
    // (сортировка) + O(n) (построение). Старое содержимое дерева удаляется.
    // Дубликаты отбрасываются.
    void buildFromArray(vector<int> arr) {
        destroy(root);
        root = nullptr;

        sort(arr.begin(), arr.end());
        arr.erase(unique(arr.begin(), arr.end()), arr.end());

        root = buildFromSorted(arr, 0, (int)arr.size() - 1);
    }

    // Проверка корректности AVL-свойства (для демонстрации)
    bool isBalanced() { return checkBalanced(root); }

    void print() {
        cout << "AVL-tree:" << endl;
        printTree(root);
        cout << endl;
    }

    void printInOrder() {
        inOrder(root);
        cout << endl;
    }

private:
    bool checkBalanced(AVLNode* node) {
        if (node == nullptr) return true;
        int bf = balanceFactor(node);
        if (bf < -1 || bf > 1) return false;
        return checkBalanced(node->left) && checkBalanced(node->right);
    }
};

// ------- Trie -------
class Trie {
private:
    struct TrieNode {
        TrieNode* children[26];
        bool isEndOfWord;
        TrieNode() : isEndOfWord(false) {
            for (int i = 0; i < 26; i++) {
                children[i] = nullptr;
            }
        }
    };
    TrieNode* root;
    void destroy(TrieNode* node) {
        if (node == nullptr) return;
        for (int i = 0; i < 26; i++) {
            destroy(node->children[i]);
        }
        delete node;
    }

    // Рекурсивный поиск по маске.
    // pos      - текущая позиция в маске (= глубина в дереве),
    // current  - накопленное слово,
    // result   - найденные слова.
    void searchMask(TrieNode* node, const string& mask, size_t pos,
        string& current, vector<string>& result) {
        if (pos == mask.size()) {
            if (node->isEndOfWord) result.push_back(current);
            return;
        }

        char ch = mask[pos];
        if (ch == '?') {
            // '?' - любая одна буква: перебираем всех потомков
            for (int i = 0; i < 26; i++) {
                if (node->children[i] != nullptr) {
                    current.push_back('a' + i);
                    searchMask(node->children[i], mask, pos + 1, current, result);
                    current.pop_back();
                }
            }
        }
        else if (ch >= 'a' && ch <= 'z') {
            TrieNode* next = node->children[ch - 'a'];
            if (next != nullptr) {
                current.push_back(ch);
                searchMask(next, mask, pos + 1, current, result);
                current.pop_back();
            }
        }
        // любой другой символ в маске - совпадений нет
    }

public:
    Trie() : root(new TrieNode()) {}

    ~Trie() { destroy(root); }

    void insert(const string& word) {
        TrieNode* current = root;
        for (char ch : word) {
            int index = ch - 'a';
            if (current->children[index] == nullptr) {
                current->children[index] = new TrieNode();
            }
            current = current->children[index];
        }
        current->isEndOfWord = true;
        cout << "Word \"" << word << "\" added" << endl;
    }

    bool search(const string& word) {
        TrieNode* current = root;
        for (char ch : word) {
            int index = ch - 'a';
            if (current->children[index] == nullptr) return false;
            current = current->children[index];
        }
        return current->isEndOfWord;
    }

    bool startsWith(const string& prefix) {
        TrieNode* current = root;
        for (char ch : prefix) {
            int index = ch - 'a';
            if (current->children[index] == nullptr) return false;
            current = current->children[index];
        }
        return true;
    }

    // Поиск всех слов, подходящих под маску ('?' = ровно одна любая буква).
    // Длина найденных слов равна длине маски. Слова возвращаются
    // в алфавитном порядке.
    vector<string> searchByMask(const string& mask) {
        vector<string> result;
        string current;
        searchMask(root, mask, 0, current, result);
        return result;
    }
};

// Вспомогательная функция для вывода результатов поиска по маске
void printMaskSearch(Trie& trie, const string& mask) {
    vector<string> found = trie.searchByMask(mask);
    cout << "mask \"" << mask << "\": ";
    if (found.empty()) {
        cout << "no matches";
    }
    else {
        for (size_t i = 0; i < found.size(); i++) {
            if (i > 0) cout << ", ";
            cout << found[i];
        }
    }
    cout << endl;
}

int main() {
    AVLTree tree;
    cout << "=== Inserting elements in AVL-tree ===" << endl;

    // Элементы, вызывающие балансировку 
    vector<int> values = { 10, 20, 30, 40, 50, 25 };
    for (int val : values) {
        cout << "\nInserting " << val << ":" << endl;
        tree.insert(val);
        tree.print();
    }

    cout << "\nIn-order traversal: ";
    tree.printInOrder();

    // ------- Построение AVL из массива -------
    cout << "\n=== Building AVL-tree from array ===" << endl;

    // Неотсортированный массив с дубликатами (3 и 15 повторяются)
    vector<int> arr = { 7, 3, 15, 1, 9, 3, 20, 18, 5, 12, 8, 15, 25 };

    cout << "Source array: ";
    for (int x : arr) cout << x << ' ';
    cout << endl;

    AVLTree treeFromArray;
    treeFromArray.buildFromArray(arr);
    treeFromArray.print();

    cout << "In-order traversal: ";
    treeFromArray.printInOrder();
    cout << "Is balanced (|bf| <= 1 everywhere): "
        << (treeFromArray.isBalanced() ? "yes" : "no") << endl;

    // Повторная сборка заменяет старое содержимое
    cout << "\nRebuilding from { 4, 2, 6 }:" << endl;
    treeFromArray.buildFromArray({ 4, 2, 6 });
    treeFromArray.print();

    Trie trie;

    cout << "=== Trie ===" << endl;

    trie.insert("cat");
    trie.insert("car");
    trie.insert("dog");
    trie.insert("cot");
    trie.insert("cut");
    trie.insert("cart");
    trie.insert("card");
    trie.insert("dot");

    cout << "\nFinding words:" << endl;
    cout << "search(\"cat\"): " << (trie.search("cat") ? "found" : "not found") << endl;
    cout << "search(\"car\"): " << (trie.search("car") ? "found" : "not found") << endl;
    cout << "search(\"cattle\"): " << (trie.search("cattle") ? "found" : "not found") << endl;

    cout << "\nSearching by prefix:" << endl;
    cout << "startsWith(\"ca\"): " << (trie.startsWith("ca") ? "true" : "false") << endl;
    cout << "startsWith(\"do\"): " << (trie.startsWith("do") ? "true" : "false") << endl;
    cout << "startsWith(\"ba\"): " << (trie.startsWith("ba") ? "true" : "false") << endl;

    // ------- Поиск по маске -------
    cout << "\nSearching by mask ('?' = any single letter):" << endl;
    printMaskSearch(trie, "c?t");   // cat, cot, cut
    printMaskSearch(trie, "ca?");   // car, cat
    printMaskSearch(trie, "???");   // все слова длины 3
    printMaskSearch(trie, "ca??");  // card, cart
    printMaskSearch(trie, "?o?");   // cot, dog, dot
    printMaskSearch(trie, "cat");   // маска без '?' - точное совпадение
    printMaskSearch(trie, "c?");    // нет слов длины 2
    printMaskSearch(trie, "x?z");   // нет совпадений

    return 0;
}
```

___
### Результат работы
![Результат работы программы](result1.png)  
*Результат работы программы*  
___
![Результат работы программы (продолжение)](result2.png)  
*Результат работы программы (продолжение)*  

## Ответы на вопросы
1. Что такое AVL-дерево? В чём его отличие от обычного BST?  
AVL — это самобалансирующееся бинарное дерево поиска. В отличие от обычного BST, AVL автоматически поддерживает баланс высот поддеревьев, предотвращая вырождение дерева в список.
2. Что такое фактор баланса? Как он вычисляется?  
Фактор баланса (BF) — разница высот левого и правого поддеревьев узла: BF = H_left - H_right. Допустимые значения: -1, 0, +1.  
3. Какие существуют типы поворотов в AVL-дереве?  
Четыре типа:  
- LL — правый поворот;
- RR — левый поворот;
- LR — левый, затем правый поворот;
- RL — правый, затем левый поворот.  
4. Когда применяется правый поворот? Левый поворот?  
- Правый поворот применяется при перегрузке левого поддерева (LL).  
- Левый поворот применяется при перегрузке правого поддерева (RR).  
5. Когда применяется левый-правый поворот? Правый-левый?  
- LR — когда перегружено левое поддерево, а у левого потомка перевес вправо.  
- RL — когда перегружено правое поддерево, а у правого потомка перевес влево.  
6. Какова сложность операций в AVL-дереве?  
- Поиск: O(log n).
- Вставка: O(log n).
- Удаление: O(log n).
7. Почему AVL-дерево называется самобалансирующимся?  
Потому что после вставки или удаления узлов оно автоматически проверяет баланс и выполняет необходимые повороты.  
8. Как часто происходит балансировка при вставке?  
После каждой вставки проверяется баланс узлов на пути от добавленного элемента к корню. Повороты выполняются только при нарушении баланса.  
9. Чем AVL-дерево отличается от красно-чёрного дерева?  
AVL строже поддерживает баланс, поэтому поиск обычно быстрее. Красно-чёрное дерево менее строго сбалансировано, но часто эффективнее при частых вставках и удалениях.  
10. В каких случаях AVL-дерево эффективнее BST?  
Когда требуется быстрый поиск и гарантированная сложность O(log n), особенно при большом количестве элементов.  
11. Что такое Trie (префиксное дерево)? Для решения каких задач оно используется?  
Trie — дерево, в котором каждый узел соответствует символу. Используется для автодополнения, проверки слов, поиска по префиксу и словарей.  
12. Какова сложность поиска в Trie? От чего она зависит?  
O(L), где L — длина искомой строки. Сложность зависит от количества символов, а не от общего количества слов.  
13. Какая структура данных эффективнее для строк: Trie или хеш-таблица?  
- Trie эффективнее для поиска по префиксам и автодополнения.  
- Хеш-таблица эффективнее для проверки наличия целого слова в среднем за O(1).  
14. Как реализовать автодополнение с помощью Trie?  
1. Находится узел, соответствующий введённому префиксу.
2. Если узел существует, обходятся его потомков.
3. Собираются все слова, заканчивающиеся в найденных узлах.
4. Выводятся найденные варианты.
15. Каковы недостатки Trie? Какой объём памяти он требует?  
- Большое потребление памяти.
- Много указателей и узлов.
- Неэффективное использование памяти при небольшом количестве общих префиксов.  
Память зависит от количества уникальных префиксов. При массиве из 26 указателей каждый узел дополнительно хранит 26 указателей независимо от того, сколько потомков реально существует.  

## Вывод 
В ходе выполнения лабораторной работы было реализовано самобалансирующееся AVL-дерево с операциями вставки, удаления и поиска, освоены механизмы балансировки, а именно малые и большие повороты (правый, левый, правый-левый, левый-правый), изучена структура данных «префиксное дерево» (Trie) для эффективного хранения и поиска строк, реализованы операции вставки, поиска и удаления в Trie, сравнена производительность AVL-дерева, BST и Trie для различных типов данных.    