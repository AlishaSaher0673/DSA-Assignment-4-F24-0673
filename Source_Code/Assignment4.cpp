#include <iostream>
#include <string>
#include <ctime>
using namespace std;

void showBanner()
{
    time_t now = time(0);
    tm *ltm = localtime(&now);
    char dateStr[20];
    char timeStr[20];
    strftime(dateStr, 20, "%d-%m-%Y", ltm);
    strftime(timeStr, 20, "%H:%M:%S", ltm);

    cout << "==========================================" << endl;
    cout << "          ASSIGNMENT 4" << endl;
    cout << "  Hashing, Trees and Graph Algorithms" << endl;
    cout << "==========================================" << endl;
    cout << "Student Name: Alisha Saher" << endl;
    cout << "Roll Number: F24-0673" << endl;
    cout << "Date: " << dateStr << endl;
    cout << "Time: " << timeStr << endl;
    cout << "==========================================" << endl;
}
// ================= PART 1: HASHING =================
const int TABLE_SIZE = 14;

int hashFunction(string key)
{
    int sum = 0;
    for (int i = 0; i < (int)key.length(); i++)
    {
        sum = sum + (unsigned char)key[i];
    }
    return (sum + 73) % TABLE_SIZE;
}

// ---------- Part 1(a): Separate Chaining ----------
struct HashNode
{
    string key;
    HashNode *next;
};

HashNode *chainTable[TABLE_SIZE];

void insertChain(string key)
{
    int bucket = hashFunction(key);
    HashNode *newNode = new HashNode;
    newNode->key = key;
    newNode->next = NULL;

    if (chainTable[bucket] == NULL)
    {
        chainTable[bucket] = newNode;
        cout << "Inserted \"" << key << "\" at Bucket " << bucket << endl;
    }
    else
    {
        HashNode *temp = chainTable[bucket];
        while (temp->next != NULL)
        {
            temp = temp->next;
        }
        temp->next = newNode;
        cout << "Inserted \"" << key << "\" at Bucket " << bucket << "  <-- COLLISION (bucket already has a key)" << endl;
    }
}

bool searchChain(string key)
{
    int bucket = hashFunction(key);
    HashNode *temp = chainTable[bucket];
    int position = 1;
    while (temp != NULL)
    {
        if (temp->key == key)
        {
            cout << "\"" << key << "\" FOUND at Bucket " << bucket << ", position " << position << " in the chain." << endl;
            return true;
        }
        temp = temp->next;
        position++;
    }
    cout << "\"" << key << "\" NOT FOUND (searched Bucket " << bucket << ")." << endl;
    return false;
}

void deleteChain(string key)
{
    int bucket = hashFunction(key);
    HashNode *temp = chainTable[bucket];
    HashNode *prev = NULL;
    while (temp != NULL && temp->key != key)
    {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL)
    {
        cout << "\"" << key << "\" not found, nothing to delete." << endl;
        return;
    }
    if (prev == NULL)
    {
        chainTable[bucket] = temp->next;
    }
    else
    {
        prev->next = temp->next;
    }
    delete temp;
    cout << "\"" << key << "\" deleted from Bucket " << bucket << "." << endl;
}

void displayChain()
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        cout << "Bucket " << i << ": ";
        HashNode *temp = chainTable[i];
        if (temp == NULL)
        {
            cout << "(empty)";
        }
        while (temp != NULL)
        {
            cout << "[" << temp->key << "]";
            if (temp->next != NULL)
            {
                cout << " -> ";
            }
            temp = temp->next;
        }
        cout << endl;
    }
}

void part1aChaining()
{
    cout << endl;
    cout << "----- PART 1(a): HASHING WITH SEPARATE CHAINING -----" << endl;
    cout << "Table size m = 14" << endl;
    cout << "Hash function: h(key) = (ASCII sum of key + 73) % 14" << endl;
    cout << endl;

    for (int i = 0; i < TABLE_SIZE; i++)
    {
        chainTable[i] = NULL;
    }

    string places[10] = {
        "Home of Alisha Saher",
        "University of Haripur",
        "Haripur Railway Station",
        "Sarai Saleh Bazaar",
        "Haripur Central Hospital",
        "Haripur City Park",
        "Khanpur Dam",
        "Tarbela Dam",
        "Ghazi Barotha",
        "Hattar Industrial Estate"
    };

    cout << "Inserting 10 places one by one:" << endl;
    for (int i = 0; i < 10; i++)
    {
        insertChain(places[i]);
    }

    cout << endl;
    cout << "Hash Table after all insertions:" << endl;
    displayChain();

    cout << endl;
    cout << "Searching for an existing place:" << endl;
    searchChain("Khanpur Dam");
    cout << "Searching for a missing place:" << endl;
    searchChain("Abbottabad");

    cout << endl;
    cout << "Deleting one place:" << endl;
    deleteChain("Haripur City Park");

    cout << endl;
    cout << "Hash Table after deletion:" << endl;
    displayChain();

    cout << endl;
    cout << "Collisions: 2 (Bucket 9 and Bucket 11 got 2 keys each)" << endl;
    cout << "Load Factor = 10 / 14 = 0.71" << endl;
}
// ---------- Part 1(b): Linear Probing ----------
string probeTable[TABLE_SIZE];
bool probeFilled[TABLE_SIZE];

int insertProbe(string key)
{
    int home = hashFunction(key);
    int slot = home;
    int probes = 0;
    while (probeFilled[slot])
    {
        slot = (slot + 1) % TABLE_SIZE;
        probes++;
    }
    probeTable[slot] = key;
    probeFilled[slot] = true;
    if (probes == 0)
    {
        cout << "Inserted \"" << key << "\" at Slot " << slot << " (home bucket " << home << ")" << endl;
    }
    else
    {
        cout << "Inserted \"" << key << "\" at Slot " << slot << " (home bucket " << home << ")  <-- COLLISION, " << probes << " extra probe(s)" << endl;
    }
    return probes;
}

bool searchProbe(string key)
{
    int home = hashFunction(key);
    int slot = home;
    while (probeFilled[slot])
    {
        if (probeTable[slot] == key)
        {
            cout << "\"" << key << "\" FOUND at Slot " << slot << " (home bucket " << home << ")." << endl;
            return true;
        }
        slot = (slot + 1) % TABLE_SIZE;
        if (slot == home)
        {
            break;
        }
    }
    cout << "\"" << key << "\" NOT FOUND (searched from home bucket " << home << ")." << endl;
    return false;
}

void displayProbe()
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        cout << "Slot " << i << ": ";
        if (probeFilled[i])
        {
            cout << "[" << probeTable[i] << "]";
        }
        else
        {
            cout << "(empty)";
        }
        cout << endl;
    }
}

void part1bProbing()
{
    cout << endl;
    cout << "----- PART 1(b): HASHING WITH LINEAR PROBING -----" << endl;
    cout << "Same 10 places, same hash function, same table size (14)." << endl;
    cout << endl;

    for (int i = 0; i < TABLE_SIZE; i++)
    {
        probeFilled[i] = false;
        probeTable[i] = "";
    }

    string places[10] = {
        "Home of Alisha Saher",
        "University of Haripur",
        "Haripur Railway Station",
        "Sarai Saleh Bazaar",
        "Haripur Central Hospital",
        "Haripur City Park",
        "Khanpur Dam",
        "Tarbela Dam",
        "Ghazi Barotha",
        "Hattar Industrial Estate"
    };

    cout << "Inserting 10 places one by one:" << endl;
    int totalProbes = 0;
    for (int i = 0; i < 10; i++)
    {
        totalProbes = totalProbes + insertProbe(places[i]);
    }

    cout << endl;
    cout << "Hash Table after all insertions (empty slots also shown):" << endl;
    displayProbe();

    cout << endl;
    cout << "Total extra probes during insertion: " << totalProbes << endl;

    cout << endl;
    cout << "Searching for an existing place:" << endl;
    searchProbe("Sarai Saleh Bazaar");
    cout << "Searching for a missing place:" << endl;
    searchProbe("Abbottabad");

    cout << endl;
    cout << "Comparison (Chaining vs Linear Probing):" << endl;
    cout << "In chaining, only 2 collisions happened and both extra keys stayed" << endl;
    cout << "inside their own bucket as a small list, so no other bucket was disturbed." << endl;
    cout << "In linear probing, the same collisions needed 5 extra probes because a" << endl;
    cout << "colliding key takes the next free slot, which can be another key's home" << endl;
    cout << "slot (this is called clustering). So for these keys, chaining handled" << endl;
    cout << "the collisions with less extra work, while probing is simpler because" << endl;
    cout << "it uses only an array and no pointers." << endl;
}
// ================= PART 2: BINARY SEARCH TREE =================
struct BSTNode
{
    int key;
    BSTNode *left;
    BSTNode *right;
};

BSTNode *newBSTNode(int key)
{
    BSTNode *n = new BSTNode;
    n->key = key;
    n->left = NULL;
    n->right = NULL;
    return n;
}

BSTNode *insertBST(BSTNode *root, int key)
{
    if (root == NULL) return newBSTNode(key);
    if (key < root->key) root->left = insertBST(root->left, key);
    else if (key > root->key) root->right = insertBST(root->right, key);
    return root;
}

void inorderBST(BSTNode *root)
{
    if (root == NULL) return;
    inorderBST(root->left);
    cout << root->key << " ";
    inorderBST(root->right);
}

void preorderBST(BSTNode *root)
{
    if (root == NULL) return;
    cout << root->key << " ";
    preorderBST(root->left);
    preorderBST(root->right);
}

void postorderBST(BSTNode *root)
{
    if (root == NULL) return;
    postorderBST(root->left);
    postorderBST(root->right);
    cout << root->key << " ";
}

int heightBST(BSTNode *root)
{
    if (root == NULL) return -1;
    int lh = heightBST(root->left);
    int rh = heightBST(root->right);
    if (lh > rh) return lh + 1;
    return rh + 1;
}

int smallestBST(BSTNode *root)
{
    while (root->left != NULL) root = root->left;
    return root->key;
}

int largestBST(BSTNode *root)
{
    while (root->right != NULL) root = root->right;
    return root->key;
}

bool searchBST(BSTNode *root, int key)
{
    if (root == NULL) return false;
    if (key == root->key) return true;
    if (key < root->key) return searchBST(root->left, key);
    return searchBST(root->right, key);
}

BSTNode *minBSTNode(BSTNode *root)
{
    while (root->left != NULL) root = root->left;
    return root;
}

BSTNode *deleteBST(BSTNode *root, int key)
{
    if (root == NULL) return root;
    if (key < root->key) root->left = deleteBST(root->left, key);
    else if (key > root->key) root->right = deleteBST(root->right, key);
    else
    {
        if (root->left == NULL) { BSTNode *t = root->right; delete root; return t; }
        if (root->right == NULL) { BSTNode *t = root->left; delete root; return t; }
        BSTNode *s = minBSTNode(root->right);
        root->key = s->key;
        root->right = deleteBST(root->right, s->key);
    }
    return root;
}

void part2BST()
{
    cout << endl;
    cout << "----- PART 2: BINARY SEARCH TREE -----" << endl;
    cout << "Keys formula: key_i = (73 + 13 x i) % 100, for i = 0 to 9" << endl;

    int keys[10];
    cout << "Generated keys: ";
    for (int i = 0; i < 10; i++)
    {
        keys[i] = (73 + 13 * i) % 100;
        cout << keys[i] << " ";
    }
    cout << endl;

    BSTNode *root = NULL;
    for (int i = 0; i < 10; i++)
    {
        root = insertBST(root, keys[i]);
    }
    cout << "All 10 keys inserted in the BST." << endl;

    cout << "Inorder traversal:   ";
    inorderBST(root);
    cout << endl;
    cout << "Preorder traversal:  ";
    preorderBST(root);
    cout << endl;
    cout << "Postorder traversal: ";
    postorderBST(root);
    cout << endl;

    cout << "Height of the tree (in edges): " << heightBST(root) << endl;
    cout << "Smallest key: " << smallestBST(root) << endl;
    cout << "Largest key: " << largestBST(root) << endl;

    cout << "Searching for key_5 = 38: ";
    if (searchBST(root, 38)) cout << "FOUND" << endl;
    else cout << "NOT FOUND" << endl;
    cout << "Searching for key 50: ";
    if (searchBST(root, 50)) cout << "FOUND" << endl;
    else cout << "NOT FOUND" << endl;

    cout << endl;
    cout << "Deleting the root key 73 (using inorder successor):" << endl;
    root = deleteBST(root, 73);
    cout << "New root: " << root->key << endl;
    cout << "Inorder traversal after deletion: ";
    inorderBST(root);
    cout << endl;
    cout << "Height after deletion: " << heightBST(root) << endl;
}
// ---------- PART 3: GRAPH (BFS + DFS) ----------
const int NUM_LOCATIONS = 7;
const char* locationNames[NUM_LOCATIONS] = {
    "University of Haripur",        // 0
    "Haripur Railway Station",      // 1
    "DHQ Hospital Haripur",         // 2
    "Sarai Saleh Bazaar",           // 3  (START)
    "Main Bazaar Haripur",          // 4
    "Khanpur Dam",                  // 5
    "Tarbela Dam"                   // 6  (DESTINATION)
};

// Alphabetical rank of each location name (for neighbour order):
// DHQ Hospital Haripur = 0, Haripur Railway Station = 1, Khanpur Dam = 2,
// Main Bazaar Haripur = 3, Sarai Saleh Bazaar = 4, Tarbela Dam = 5,
// University of Haripur = 6
const int alphaRank[NUM_LOCATIONS] = {6, 1, 0, 4, 3, 2, 5};

struct GraphNode {
    int dest;
    double weight;
    GraphNode* next;
};

GraphNode* adjList[NUM_LOCATIONS];

void addGraphEdge(int src, int dest, double weight) {
    GraphNode* node = new GraphNode;
    node->dest = dest;
    node->weight = weight;
    node->next = NULL;
    // insert in alphabetical order of location name
    if (adjList[src] == NULL || alphaRank[dest] < alphaRank[adjList[src]->dest]) {
        node->next = adjList[src];
        adjList[src] = node;
    } else {
        GraphNode* cur = adjList[src];
        while (cur->next != NULL && alphaRank[cur->next->dest] < alphaRank[dest]) {
            cur = cur->next;
        }
        node->next = cur->next;
        cur->next = node;
    }
}

void addUndirectedEdge(int a, int b, double weight) {
    addGraphEdge(a, b, weight);
    addGraphEdge(b, a, weight);
}

void displayAdjList() {
    cout << "Adjacency List (neighbours in alphabetical order of location name):" << endl;
    for (int i = 0; i < NUM_LOCATIONS; i++) {
        cout << i << " (" << locationNames[i] << "): ";
        GraphNode* cur = adjList[i];
        while (cur != NULL) {
            cout << cur->dest << " (" << locationNames[cur->dest] << ", " << cur->weight << " km)";
            if (cur->next != NULL) cout << "  ->  ";
            cur = cur->next;
        }
        cout << endl;
    }
    cout << endl;
}

void bfsGraph(int start) {
    bool visited[NUM_LOCATIONS];
    for (int i = 0; i < NUM_LOCATIONS; i++) visited[i] = false;
    int queue[NUM_LOCATIONS];
    int front = 0, rear = 0;
    visited[start] = true;
    queue[rear++] = start;
    cout << "BFS traversal starting from vertex 3 (Sarai Saleh Bazaar):" << endl;
    while (front < rear) {
        int v = queue[front++];
        cout << v << " (" << locationNames[v] << ")   ";
        GraphNode* cur = adjList[v];
        while (cur != NULL) {
            if (!visited[cur->dest]) {
                visited[cur->dest] = true;
                queue[rear++] = cur->dest;
            }
            cur = cur->next;
        }
    }
    cout << endl << endl;
}

void dfsVisit(int v, bool visited[]) {
    visited[v] = true;
    cout << v << " (" << locationNames[v] << ")   ";
    GraphNode* cur = adjList[v];
    while (cur != NULL) {
        if (!visited[cur->dest]) {
            dfsVisit(cur->dest, visited);
        }
        cur = cur->next;
    }
}

void part3Graph() {
    cout << "----- PART 3: GRAPH (BFS + DFS) -----" << endl;
    cout << "Locations (vertices 0 to 6):" << endl;
    for (int i = 0; i < NUM_LOCATIONS; i++) {
        cout << "  " << i << " - " << locationNames[i];
        if (i == 3) cout << "   (START)";
        if (i == 6) cout << "   (DESTINATION)";
        cout << endl;
    }
    cout << endl;

    for (int i = 0; i < NUM_LOCATIONS; i++) adjList[i] = NULL;

    // 12 roads with distances taken from Google Maps (driving mode, shortest route)
    cout << "Roads (12 unique roads, distances from Google Maps):" << endl;
    cout << "  0 - 1 : 4.6 km    (University of Haripur - Haripur Railway Station)" << endl;
    cout << "  0 - 3 : 8.6 km    (University of Haripur - Sarai Saleh Bazaar)" << endl;
    cout << "  0 - 2 : 5.3 km    (University of Haripur - DHQ Hospital Haripur)" << endl;
    cout << "  1 - 3 : 6.1 km    (Haripur Railway Station - Sarai Saleh Bazaar)" << endl;
    cout << "  1 - 4 : 2.9 km    (Haripur Railway Station - Main Bazaar Haripur)" << endl;
    cout << "  2 - 4 : 2.7 km    (DHQ Hospital Haripur - Main Bazaar Haripur)" << endl;
    cout << "  2 - 3 : 6.8 km    (DHQ Hospital Haripur - Sarai Saleh Bazaar)" << endl;
    cout << "  3 - 4 : 5.2 km    (Sarai Saleh Bazaar - Main Bazaar Haripur)" << endl;
    cout << "  4 - 5 : 28.4 km   (Main Bazaar Haripur - Khanpur Dam)" << endl;
    cout << "  3 - 5 : 31.4 km   (Sarai Saleh Bazaar - Khanpur Dam)" << endl;
    cout << "  5 - 6 : 75.9 km   (Khanpur Dam - Tarbela Dam)" << endl;
    cout << "  4 - 6 : 54.8 km   (Main Bazaar Haripur - Tarbela Dam)" << endl;
    cout << endl;

    addUndirectedEdge(0, 1, 4.6);
    addUndirectedEdge(0, 3, 8.6);
    addUndirectedEdge(0, 2, 5.3);
    addUndirectedEdge(1, 3, 6.1);
    addUndirectedEdge(1, 4, 2.9);
    addUndirectedEdge(2, 4, 2.7);
    addUndirectedEdge(2, 3, 6.8);
    addUndirectedEdge(3, 4, 5.2);
    addUndirectedEdge(4, 5, 28.4);
    addUndirectedEdge(3, 5, 31.4);
    addUndirectedEdge(5, 6, 75.9);
    addUndirectedEdge(4, 6, 54.8);

    displayAdjList();
    bfsGraph(3);

    bool visited[NUM_LOCATIONS];
    for (int i = 0; i < NUM_LOCATIONS; i++) visited[i] = false;
    cout << "DFS traversal starting from vertex 3 (Sarai Saleh Bazaar):" << endl;
    dfsVisit(3, visited);
    cout << endl;
}
// ---------- PART 4: DIJKSTRA WITH OWN MIN-HEAP ----------
struct HeapNode {
    int vertex;
    double dist;
};

const int HEAP_MAX = 50;
HeapNode minHeap[HEAP_MAX];
int heapSize = 0;
int heapOpCount = 0;   // counts insert + extractMin operations

bool heapLess(HeapNode a, HeapNode b) {
    // smaller distance first; tie -> smaller vertex first
    if (a.dist < b.dist - 1e-9) return true;
    if (b.dist < a.dist - 1e-9) return false;
    return a.vertex < b.vertex;
}

void heapSwap(int i, int j) {
    HeapNode tmp = minHeap[i];
    minHeap[i] = minHeap[j];
    minHeap[j] = tmp;
}

void displayHeap(const char* opName) {
    cout << "  Heap after operation " << heapOpCount << " (" << opName << "): ";
    if (heapSize == 0) {
        cout << "[empty]";
    } else {
        cout << "[ ";
        for (int i = 0; i < heapSize; i++) {
            cout << "(" << minHeap[i].vertex << ", " << minHeap[i].dist << " km)";
            if (i < heapSize - 1) cout << "  ";
        }
        cout << " ]";
    }
    cout << endl;
}

void heapInsert(int vertex, double dist) {
    HeapNode node;
    node.vertex = vertex;
    node.dist = dist;
    minHeap[heapSize] = node;
    int i = heapSize;
    heapSize++;
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (heapLess(minHeap[i], minHeap[parent])) {
            heapSwap(i, parent);
            i = parent;
        } else {
            break;
        }
    }
    heapOpCount++;
    if (heapOpCount <= 5) displayHeap("insert");
}

HeapNode heapExtractMin() {
    HeapNode minNode = minHeap[0];
    heapSize--;
    minHeap[0] = minHeap[heapSize];
    int i = 0;
    while (true) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;
        if (left < heapSize && heapLess(minHeap[left], minHeap[smallest])) smallest = left;
        if (right < heapSize && heapLess(minHeap[right], minHeap[smallest])) smallest = right;
        if (smallest != i) {
            heapSwap(i, smallest);
            i = smallest;
        } else {
            break;
        }
    }
    heapOpCount++;
    if (heapOpCount <= 5) displayHeap("extractMin");
    return minNode;
}

void part4Dijkstra() {
    // If Part 3 was not run before, the graph is empty, so build it here
if (adjList[3] == NULL) {
    for (int i = 0; i < NUM_LOCATIONS; i++) adjList[i] = NULL;
    addUndirectedEdge(0, 1, 4.6);
    addUndirectedEdge(0, 3, 8.6);
    addUndirectedEdge(0, 2, 5.3);
    addUndirectedEdge(1, 3, 6.1);
    addUndirectedEdge(1, 4, 2.9);
    addUndirectedEdge(2, 4, 2.7);
    addUndirectedEdge(2, 3, 6.8);
    addUndirectedEdge(3, 4, 5.2);
    addUndirectedEdge(4, 5, 28.4);
    addUndirectedEdge(3, 5, 31.4);
    addUndirectedEdge(5, 6, 75.9);
    addUndirectedEdge(4, 6, 54.8);
}
    cout << "----- PART 4: DIJKSTRA (SHORTEST PATH FROM VERTEX 3) -----" << endl;
    const double INF = 1e9;
    double dist[NUM_LOCATIONS];
    int parent[NUM_LOCATIONS];
    bool finalized[NUM_LOCATIONS];
    for (int i = 0; i < NUM_LOCATIONS; i++) {
        dist[i] = INF;
        parent[i] = -1;
        finalized[i] = false;
    }
    dist[3] = 0;
    heapSize = 0;
    heapOpCount = 0;
    heapInsert(3, 0);

    int staleSkipped = 0;
    while (heapSize > 0) {
        HeapNode cur = heapExtractMin();
        // lazy deletion: skip stale entries
        if (cur.dist > dist[cur.vertex] + 1e-9) {
            staleSkipped++;
            continue;
        }
        int u = cur.vertex;
        if (finalized[u]) continue;
        finalized[u] = true;
        GraphNode* edge = adjList[u];
        while (edge != NULL) {
            int v = edge->dest;
            if (!finalized[v]) {
                double newDist = dist[u] + edge->weight;
                if (newDist < dist[v] - 1e-9) {
                    dist[v] = newDist;
                    parent[v] = u;
                    heapInsert(v, newDist);
                }
            }
            edge = edge->next;
        }
    }

    cout << "Shortest distances from vertex 3 (Sarai Saleh Bazaar):" << endl;
    for (int i = 0; i < NUM_LOCATIONS; i++) {
        cout << "  3 -> " << i << " (" << locationNames[i] << "): " << dist[i] << " km";
        if (parent[i] != -1) cout << "   (via " << parent[i] << " " << locationNames[parent[i]] << ")";
        cout << endl;
    }
    cout << endl;

    // full path to destination vertex 6
    cout << "Shortest path from 3 (Sarai Saleh Bazaar) to 6 (Tarbela Dam):" << endl;
    int path[NUM_LOCATIONS];
    int len = 0;
    int v = 6;
    while (v != -1) {
        path[len++] = v;
        v = parent[v];
    }
    for (int i = len - 1; i >= 0; i--) {
        cout << path[i] << " (" << locationNames[path[i]] << ")";
        if (i > 0) cout << "  ->  ";
    }
    cout << endl;
    cout << "Total distance: " << dist[6] << " km" << endl;
    cout << "Stale heap entries skipped: " << staleSkipped << endl;
    cout << endl;
    cout << "Why a min-heap helps:" << endl;
    cout << "  Dijkstra always needs the unvisited vertex with the smallest distance." << endl;
    cout << "  Without a heap we must scan all vertices every time (slow for big graphs)." << endl;
    cout << "  A min-heap gives that vertex in O(log V) time, so Dijkstra runs much faster." << endl;
}
// ---------- PART 5: TOPOLOGICAL SORT (KAHN'S ALGORITHM) ----------
const int NUM_COURSES = 6;
const char* courseNames[NUM_COURSES] = {
    "PF (Programming Fundamentals)",              // 0
    "OOP (Object Oriented Programming)",          // 1
    "DSA (Data Structures and Algorithms)",       // 2
    "AOA (Design and Analysis of Algorithms)",    // 3
    "DBMS (Database Management Systems)",         // 4
    "Web Engineering"                             // 5
};

// Kahn's algorithm with our own array-based queue (std::queue is not used).
// Returns the number of courses processed. If it is less than NUM_COURSES,
// the graph has a cycle.
int kahnTopo(int adj[NUM_COURSES][NUM_COURSES], int order[NUM_COURSES]) {
    int indegree[NUM_COURSES];
    for (int i = 0; i < NUM_COURSES; i++) indegree[i] = 0;
    for (int i = 0; i < NUM_COURSES; i++) {
        for (int j = 0; j < NUM_COURSES; j++) {
            if (adj[i][j] == 1) indegree[j]++;
        }
    }

    int queue[NUM_COURSES];
    int front = 0, rear = 0;
    for (int i = 0; i < NUM_COURSES; i++) {
        if (indegree[i] == 0) queue[rear++] = i;
    }

    int processed = 0;
    while (front < rear) {
        int u = queue[front++];
        order[processed++] = u;
        for (int v = 0; v < NUM_COURSES; v++) {
            if (adj[u][v] == 1) {
                indegree[v]--;
                if (indegree[v] == 0) queue[rear++] = v;
            }
        }
    }
    return processed;
}

void printDependencies(int adj[NUM_COURSES][NUM_COURSES]) {
    cout << "Dependencies (A -> B means A must be taken before B):" << endl;
    for (int i = 0; i < NUM_COURSES; i++) {
        for (int j = 0; j < NUM_COURSES; j++) {
            if (adj[i][j] == 1) {
                cout << "  " << courseNames[i] << "  ->  " << courseNames[j] << endl;
            }
        }
    }
    cout << endl;
}

void part5Topo() {
    cout << "----- PART 5: TOPOLOGICAL SORT (COURSE PREREQUISITES) -----" << endl;
    cout << "Courses (vertices 0 to 5):" << endl;
    for (int i = 0; i < NUM_COURSES; i++) {
        cout << "  " << i << " - " << courseNames[i] << endl;
    }
    cout << endl;

    int adj[NUM_COURSES][NUM_COURSES];
    for (int i = 0; i < NUM_COURSES; i++) {
        for (int j = 0; j < NUM_COURSES; j++) adj[i][j] = 0;
    }
    // 6 dependencies (prerequisite chain + DSA is also needed for DBMS)
    adj[0][1] = 1;   // PF -> OOP
    adj[1][2] = 1;   // OOP -> DSA
    adj[2][3] = 1;   // DSA -> AOA
    adj[2][4] = 1;   // DSA -> DBMS
    adj[3][4] = 1;   // AOA -> DBMS
    adj[4][5] = 1;   // DBMS -> Web Engineering

    printDependencies(adj);

    int order[NUM_COURSES];
    int processed = kahnTopo(adj, order);
    cout << "Topological order (Kahn's algorithm):" << endl;
    cout << "  ";
    for (int i = 0; i < processed; i++) {
        cout << order[i] << " (" << courseNames[order[i]] << ")";
        if (i < processed - 1) cout << "  ->  ";
    }
    cout << endl;
    cout << "Processed " << processed << " of " << NUM_COURSES << " courses." << endl;
    if (processed == NUM_COURSES) {
        cout << "Valid ordering: YES (no cycle in the prerequisite graph)." << endl;
    } else {
        cout << "Valid ordering: NO (cycle detected)." << endl;
    }
    cout << endl;

    // Cycle detection: add the reverse of the DSA -> AOA edge (AOA -> DSA)
    cout << "----- CYCLE DETECTION -----" << endl;
    cout << "Adding the reverse edge: AOA -> DSA (opposite of DSA -> AOA)." << endl;
    cout << "Now DSA needs AOA and AOA needs DSA, so neither can come first." << endl << endl;
    adj[3][2] = 1;   // AOA -> DSA (reverse edge)

    printDependencies(adj);

    int order2[NUM_COURSES];
    int processed2 = kahnTopo(adj, order2);
    cout << "Topological order after adding the reverse edge:" << endl;
    cout << "  ";
    for (int i = 0; i < processed2; i++) {
        cout << order2[i] << " (" << courseNames[order2[i]] << ")";
        if (i < processed2 - 1) cout << "  ->  ";
    }
    cout << endl;
    cout << "Processed " << processed2 << " of " << NUM_COURSES << " courses." << endl;
    if (processed2 == NUM_COURSES) {
        cout << "Valid ordering: YES (no cycle in the prerequisite graph)." << endl;
    } else {
        cout << "Valid ordering: NO - CYCLE DETECTED! Only " << processed2
             << " courses could be ordered, the rest are stuck in the cycle." << endl;
    }
}
int main() {
    showBanner();
    int choice;
    do {
        cout << endl;
        cout << "========== MENU ==========" << endl;
        cout << "1. Part 1(a) - Hashing: Separate Chaining" << endl;
        cout << "2. Part 1(b) - Hashing: Linear Probing" << endl;
        cout << "3. Part 2 - Binary Search Tree" << endl;
        cout << "4. Part 3 - Graph: BFS and DFS" << endl;
        cout << "5. Part 4 - Dijkstra Shortest Path" << endl;
        cout << "6. Part 5 - Topological Sort" << endl;
        cout << "7. Run All Parts" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        cout << endl;
        switch (choice) {
            case 1: part1aChaining(); break;
            case 2: part1bProbing(); break;
            case 3: part2BST(); break;
            case 4: part3Graph(); break;
            case 5: part4Dijkstra(); break;
            case 6: part5Topo(); break;
            case 7:
                part1aChaining();
                part1bProbing();
                part2BST();
                part3Graph();
                part4Dijkstra();
                part5Topo();
                break;
            case 0:
                cout << "Exiting program. Thank you!" << endl;
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    } while (choice != 0);
    return 0;
}
