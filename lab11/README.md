# Лабораторная работа №11: Представление графов. DFS и BFS  
**Вариант:** 12  
**Технология:** C++  

## Содержание  
- [Лабораторная работа №11: Представление графов. DFS и BFS](#лабораторная-работа-11-представление-графов-dfs-и-bfs)
  - [Содержание](#содержание)
  - [Цели работы](#цели-работы)
  - [Теоретическая часть](#теоретическая-часть)
  - [Выполнение индивидуального задания](#выполнение-индивидуального-задания)
    - [Результат работы](#результат-работы)
  - [Ответы на вопросы](#ответы-на-вопросы)
  - [Вывод](#вывод)

## Цели работы  
1. Изучить способы представления графов в памяти компьютера: матрица смежности и список смежности.  
2. Освоить алгоритмы обхода графа: поиск в глубину (DFS) и поиск в ширину (BFS).  
3. Научиться применять DFS и BFS для решения практических задач (поиск компонент связности, кратчайших путей).  
4. Проанализировать сложность алгоритмов для разных способов представления графа.  
5. Сравнить эффективность матрицы смежности и списка смежности.  

## Теоретическая часть  
**Граф** - это совокупность вершин (узлов) и рёбер (связей) между ними.  

**Матрица смежности** - это квадратная матрица размером V × V, где элемент matrix[i][j] = 1, если есть ребро из вершины i в вершину j.  

**Список смежности** - это массив списков, где для каждой вершины хранится список смежных с ней вершин.  

**Поиск в глубину (DFS)**: идём «в глубину», пока не достигнем тупика, затем возвращаемся и исследуем другие пути.  

**Поиск в ширину**: сначала посещаем все соседние вершины, затем переходим к их соседям (по уровням).  

## Выполнение индивидуального задания  
В рамках индивидуального задания необходимо реализовать ориентированную матрицу смежности с петлями, рекурсивный DFS и BFS, алгоритм поиска диаметра графа через двойной BFS, программу создания графа по заданию (количество вершин и рёбер),  выполнения обход DFS и BFS, начиная с указанной вершины, нахождения всех компонентов связности и их вывода, нахождения кратчайшего пути между вершинами с помощью BFS.  

Код для индивидуального задания  
``` cpp
#include <iostream>
#include <vector>
#include <stack>
#include <queue>
#include <algorithm>   // reverse, max
#include <iomanip>     // setw

using namespace std;

// Ориентированный граф на матрице смежности (с петлями)
class DirectedMatrixGraph {
private:
    int V;
    vector<vector<int>> mat;   // mat[u][v] = 1, если есть дуга u -> v

    bool valid(int v) const { return v >= 0 && v < V; }

public:
    DirectedMatrixGraph(int vertices) : V(vertices), mat(vertices, vector<int>(vertices, 0)) {}

    // Добавляет дугу u - v. Условие u == v разрешено: это петля (mat[u][u] = 1).
    // В отличие от неориентированного графа, симметричная дуга v - u не добавляется.
    bool addEdge(int u, int v) {
        if (!valid(u) || !valid(v)) return false;
        mat[u][v] = 1;
        return true;
    }

    bool hasEdge(int u, int v) const { return valid(u) && valid(v) && mat[u][v] == 1; }

    // Петли - это единицы на главной диагонали
    int countLoops() const {
        int cnt = 0;
        for (int i = 0; i < V; i++) cnt += mat[i][i];
        return cnt;
    }

    void print() const {
        cout << "     ";
        for (int j = 0; j < V; j++) cout << setw(3) << j;
        cout << "\n";
        for (int i = 0; i < V; i++) {
            cout << setw(3) << i << ": ";
            for (int j = 0; j < V; j++) cout << setw(3) << mat[i][j];
            cout << "\n";
        }
        cout << "Loops: " << countLoops() << "\n";
    }
};

// Неориентированный граф на списках смежности
class Graph {
private:
    int V;
    vector<vector<int>> adj;

    bool valid(int v) const { return v >= 0 && v < V; }

    // Рекурсивный DFS с печатью
    void DFS_util(int v, vector<bool>& visited) const {
        visited[v] = true;
        cout << v << " ";
        for (int u : adj[v])
            if (!visited[u]) DFS_util(u, visited);
    }

    // Рекурсивный DFS без печати: собирает вершины компоненты в comp
    void DFS_collect(int v, vector<bool>& visited, vector<int>& comp) const {
        visited[v] = true;
        comp.push_back(v);
        for (int u : adj[v])
            if (!visited[u]) DFS_collect(u, visited, comp);
    }

    // Итеративный BFS: заполняет dist (расстояния от start, -1 = недостижима)
    // и возвращает самую дальнюю вершину (последнюю извлечённую из очереди).
    int bfsFarthest(int start, vector<int>& dist) const {
        dist.assign(V, -1);
        queue<int> q;
        dist[start] = 0;
        q.push(start);
        int last = start;
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            last = v;  // BFS обходит вершины по неубыванию расстояния
            for (int u : adj[v]) {
                if (dist[u] == -1) {
                    dist[u] = dist[v] + 1;
                    q.push(u);
                }
            }
        }
        return last;
    }

public:
    Graph(int vertices) : V(vertices) { adj.resize(V); }

    // Добавляет неориентированное ребро. Возвращает false при неверных номерах.
    bool addEdge(int u, int v) {
        if (!valid(u) || !valid(v)) return false;
        adj[u].push_back(v);
        if (u != v) adj[v].push_back(u);  // петлю не дублируем
        return true;
    }

    int size() const { return V; }

    // Рекурсивный DFS 
    void DFS(int start) const {
        if (!valid(start)) { cout << "Incorrect starting vertice\n"; return; }
        vector<bool> visited(V, false);
        cout << "DFS (recursive): ";
        DFS_util(start, visited);
        cout << endl;
    }

    // Итеративный DFS (порядок такой же, как у рекурсивного)
    void DFS_iterative(int start) const {
        if (!valid(start)) return;
        vector<bool> visited(V, false);
        stack<int> st;
        st.push(start);

        cout << "DFS (iterative): ";
        while (!st.empty()) {
            int v = st.top();
            st.pop();
            if (visited[v]) continue;   // вершину могли добавить в стек несколько раз
            visited[v] = true;          // помечаем при извлечении, а не при добавлении
            cout << v << " ";
            // Кладём соседей в обратном порядке, чтобы первый сосед обрабатывался первым
            for (auto it = adj[v].rbegin(); it != adj[v].rend(); ++it)
                if (!visited[*it]) st.push(*it);
        }
        cout << endl;
    }

    // Итеративный BFS
    void BFS(int start) const {
        if (!valid(start)) { cout << "Incorrect starting vertice\n"; return; }
        vector<bool> visited(V, false);
        queue<int> q;
        visited[start] = true;
        q.push(start);

        cout << "BFS: ";
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            cout << v << " ";
            for (int u : adj[v]) {
                if (!visited[u]) {
                    visited[u] = true;
                    q.push(u);
                }
            }
        }
        cout << endl;
    }

    void print() const {
        for (int i = 0; i < V; i++) {
            cout << i << ": ";
            for (int u : adj[i]) cout << u << " ";
            cout << endl;
        }
    }

    // Компоненты связности
    vector<vector<int>> components() const {
        vector<bool> visited(V, false);
        vector<vector<int>> result;
        for (int i = 0; i < V; i++) {
            if (!visited[i]) {
                vector<int> comp;
                DFS_collect(i, visited, comp);
                result.push_back(comp);
            }
        }
        return result;
    }

    int countConnectedComponents() const { return (int)components().size(); }

    void printComponents() const {
        vector<vector<int>> comps = components();
        cout << "Quantity of the connected components: " << comps.size() << endl;
        for (size_t i = 0; i < comps.size(); i++) {
            cout << "  Component " << i + 1 << ": { ";
            for (int v : comps[i]) cout << v << " ";
            cout << "}" << endl;
        }
    }

    // Кратчайший путь через BFS
    vector<int> shortestPath(int start, int end) const {
        vector<int> path;
        if (!valid(start) || !valid(end)) return path;

        vector<int> dist(V, -1), prev(V, -1);
        queue<int> q;
        dist[start] = 0;
        q.push(start);

        while (!q.empty()) {
            int v = q.front();
            q.pop();
            if (v == end) break;  // дошли до цели - дальше искать не нужно
            for (int u : adj[v]) {
                if (dist[u] == -1) {
                    dist[u] = dist[v] + 1;
                    prev[u] = v;   // запоминаем, откуда пришли
                    q.push(u);
                }
            }
        }

        if (dist[end] == -1) return path;  // пути нет - пустой вектор

        // Восстановление пути от конца к началу
        for (int v = end; v != -1; v = prev[v]) path.push_back(v);
        reverse(path.begin(), path.end());
        return path;
    }

    void printPath(int start, int end) const {
        if (!valid(start) || !valid(end)) {
            cout << "Incorrect nums of the vertices\n";
            return;
        }
        vector<int> path = shortestPath(start, end);
        if (path.empty()) {
            cout << "Path between " << start << " and " << end << " doesn't exist" << endl;
            return;
        }
        cout << "The shortest path from " << start << " to " << end << ": ";
        for (size_t i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i + 1 < path.size()) cout << " -> ";
        }
        cout << " (length: " << path.size() - 1 << ")" << endl;
    }

    // Диаметр через двойной BFS 
    // Берётся BFS из произвольной вершины; находится самая дальняя вершина a;
    // BFS из a - самое большое расстояние и есть диаметр.
    // Если граф несвязный, считаем диаметр каждой компоненты и берём максимум.
    int diameter() const {
        vector<bool> seen(V, false);
        int best = 0;
        for (int i = 0; i < V; i++) {
            if (seen[i]) continue;

            vector<int> d1, d2;
            int a = bfsFarthest(i, d1);          // 1-й BFS
            for (int j = 0; j < V; j++)          // помечаем всю компоненту
                if (d1[j] != -1) seen[j] = true;

            int b = bfsFarthest(a, d2);          // 2-й BFS
            best = max(best, d2[b]);
        }
        return best;
    }
};

int main() {

    int n, m;
    cout << "Enter a quantity of vertices and edges: ";
    cin >> n >> m;
    if (n <= 0 || m < 0) {
        cout << "Incorrect data\n";
        return 1;
    }

    Graph g(n);                    // неориентированный граф (списки смежности)
    DirectedMatrixGraph dg(n);     // ориентированный граф (матрица), для задания 1

    cout << "Enter " << m << " edjes (pairs of vertices from 0 to " << n - 1 << "):\n";
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        if (!g.addEdge(u, v)) {
            cout << "  Edge (" << u << ", " << v << ") missed: incorrect nums\n";
            continue;
        }
        dg.addEdge(u, v);          // то же ребро как дуга u - v (u == v даёт петлю)
    }

    cout << "\n=== Adjacency list ===\n";
    g.print();

    cout << "\n=== Adjacency matrix ===\n";
    dg.print();

    int start;
    cout << "\nEnter starting vertice for traverses: ";
    cin >> start;
    cout << "\n=== Traverses of the graph ===\n";
    g.DFS(start);
    g.DFS_iterative(start);
    g.BFS(start);

    cout << "\n=== Components of adjacency ===\n";
    g.printComponents();

    int s, t;
    cout << "\nEnter the pair of vertices for searching the shortest path: ";
    cin >> s >> t;
    cout << "\n=== The shortest path (BFS) ===\n";
    g.printPath(s, t);

    cout << "\n=== Diameter ===\n";
    cout << "Diameter of the graph: " << g.diameter() << endl;

    return 0;
}
```

___
### Результат работы
![Результат работы программы](result.png)  
*Результат работы программы*  
___

## Ответы на вопросы
1. Что такое граф? Из каких элементов он состоит?  
Граф — это структура данных, состоящая из вершин (V) и рёбер (E), которые соединяют вершины.  
2. Чем отличается ориентированный граф от неориентированного?   
В ориентированном графе рёбра имеют направление, в неориентированный графе — не имеют, связь работает в обе стороны.  
3. Что такое матрица смежности? Каковы её достоинства и недостатки?  
Матрица смежности — это двумерный массив V × V, где matrix[i][j] показывает наличие ребра между вершинами i и j.  
Достоинства:  
- быстрая проверка наличия ребра — O(1);  
- простая реализация.  
Недостатки:  
- требует O(V²) памяти;  
- неэффективна для разреженных графов.  
4. Что такое список смежности? Каковы его достоинства и недостатки?  
Список смежности — это массив списков, где для каждой вершины хранятся её соседи. В C++ обычно используется vector<vector<int>> adj.  
Достоинства:  
- экономит память для разреженных графов.  
- удобно перебирать соседей.  
Недостатки:  
- проверка наличия ребра может занимать O(degree(v)).  
5. В каких случаях лучше использовать матрицу смежности, а в каких - список смежности?  
- Матрицу смежности лучше использовать для плотных графов, где много рёбер.  
- Список смежности лучше использовать для разреженных графов, где мало рёбер.  
6. Какова сложность проверки наличия ребра в матрице смежности? В списке смежности?  
- Матрица смежности — O(1).  
- Список смежности — O(degree(v)), где degree(v) — количество соседей вершины.  
7. Какова сложность перебора всех соседей вершины в матрице смежности? В списке смежности?  
- Матрица смежности — O(V), так как нужно проверить всю строку.
- Список смежности — O(degree(v)), так как перебираются только существующие соседи.
8. Что такое поиск в глубину (DFS)? Как он работает?  
DFS (Depth-First Search) — алгоритм обхода графа в глубину. Он старается пройти как можно дальше по одной ветке, используя рекурсию или стек (stack).  
9. Какие задачи решаются с помощью DFS?  
- Поиск пути между вершинами.
- Поиск компонент связности.
- Обнаружение циклов.
- Обход всех вершин графа.  
10. Что такое поиск в ширину (BFS)? Как он работает?  
BFS (Breadth-First Search) — алгоритм обхода графа в ширину. Он сначала посещает всех ближайших соседей, затем соседей следующего уровня. Использует очередь (queue).  
11. Какие задачи решаются с помощью BFS?  
- Поиск кратчайшего пути в невзвешенном графе.
- Поиск расстояния между вершинами.
- Поиск вершин на определённом расстоянии.
- Обход графа по уровням.  
12. В чём отличие рекурсивной реализации DFS от итеративной?  
- Рекурсивная реализация использует вызовы функции, а стек вызовов управляется автоматически.
- Итеративная реализация использует явный стек (stack), которым программист управляет самостоятельно.  
13. Почему BFS находит кратчайший путь в невзвешенном графе, а DFS - нет?  
BFS посещает вершины по уровням, поэтому сначала находит путь с минимальным количеством рёбер. DFS может сначала пройти по длинному пути и не гарантирует нахождение кратчайшего.  
14. Как найти компоненты связности графа с помощью DFS?  
Нужно создать массив visited и пройти циклом по всем вершинам. Если вершина ещё не посещена, запускаем из неё DFS и увеличиваем счётчик компонент связности на 1. Каждый такой обход находит одну компоненту.  
15. Как проверить наличие цикла в графе с помощью DFS?  
В неориентированном графе во время DFS проверяем соседей текущей вершины. Если сосед уже посещён и не является родителем текущей вершины, значит, в графе есть цикл.  
В ориентированном графе для проверки цикла используют состояния вершин: если DFS встречает вершину, которая уже находится в текущем стеке рекурсии, значит, есть цикл.  

## Вывод 
В ходе выполнения лабораторной работы были изучены способы представления графов в памяти компьютера (матрица смежности и список смежности), освоены алгоритмы обхода графа (поиск в глубину (DFS) и поиск в ширину (BFS)), получены навыки  применения DFS и BFS для решения практических задач (поиск компонент связности, кратчайших путей), проанализирована сложность алгоритмов для разных способов представления графа, сравнена эффективность матрицы смежности и списка смежности.  