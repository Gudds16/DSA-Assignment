#include <iostream>
using namespace std;

#define MAX 100
#define INF 999999

class PipelineNetwork {
private:
  int vertices;
  int graph[MAX][MAX];
  
  int findMinKey(int key[], bool mstSet[]) {
    int min = INF;
    int minIndex = -1;
    
    for (int v = 0; v < vertices; v++) {
      if (!mstSet[v] && key[v] < min) {
        min = key[v];
        minIndex = v;
      }
    }
    return minIndex;
  }
  
  void printMST(int parent[], int graph[MAX][MAX]) {
    cout << "\n=== Water Pipeline Network Layout ===" << endl;
    cout << "Connection\t\tCost (in thousands)" << endl;
    int totalCost = 0;
    
    for (int i = 1; i < vertices; i++) {
      cout << "House " << parent[i] << " - House " << i << "\t\t" << graph[i][parent[i]] << endl;
      totalCost += graph[i][parent[i]];
    }
    
    cout << "\nTotal Cost: " << totalCost << " thousands" << endl;
    cout << "Total Houses Connected: " << vertices << endl;
  }
  
public:
  PipelineNetwork(int v) {
    vertices = v;
    for (int i = 0; i < MAX; i++) {
      for (int j = 0; j < MAX; j++) {
        graph[i][j] = 0;
      }
    }
  }
  
  void addConnection(int house1, int house2, int cost) {
    graph[house1][house2] = cost;
    graph[house2][house1] = cost;
  }
  
  void primMST() {
    int parent[MAX];
    int key[MAX];
    bool mstSet[MAX];
    
    for (int i = 0; i < vertices; i++) {
      key[i] = INF;
      mstSet[i] = false;
    }
    
    key[0] = 0;
    parent[0] = -1;
    
    for (int count = 0; count < vertices - 1; count++) {
      int u = findMinKey(key, mstSet);
      mstSet[u] = true;
      
      for (int v = 0; v < vertices; v++) {
        if (graph[u][v] && !mstSet[v] && graph[u][v] < key[v]) {
          parent[v] = u;
          key[v] = graph[u][v];
        }
      }
    }
    
    printMST(parent, graph);
  }
  
  void displayGraph() {
    cout << "\n=== Available Pipeline Connections ===" << endl;
    cout << "House1\tHouse2\tCost" << endl;
    for (int i = 0; i < vertices; i++) {
      for (int j = i + 1; j < vertices; j++) {
        if (graph[i][j] != 0) {
          cout << i << "\t" << j << "\t" << graph[i][j] << endl;
        }
      }
    }
  }
};

class KruskalPipelineNetwork {
private:
  struct Edge {
    int src;
    int dest;
    int cost;
  };
  
  int vertices;
  Edge edges[MAX];
  int edgeCount;
  int parent[MAX];
  
  int find(int i) {
    if (parent[i] == i) {
      return i;
    }
    return find(parent[i]);
  }
  
  void unionSets(int x, int y) {
    int xroot = find(x);
    int yroot = find(y);
    parent[xroot] = yroot;
  }
  
  void sortEdges() {
    for (int i = 0; i < edgeCount - 1; i++) {
      for (int j = 0; j < edgeCount - i - 1; j++) {
        if (edges[j].cost > edges[j + 1].cost) {
          Edge temp = edges[j];
          edges[j] = edges[j + 1];
          edges[j + 1] = temp;
        }
      }
    }
  }
  
public:
  KruskalPipelineNetwork(int v) {
    vertices = v;
    edgeCount = 0;
    for (int i = 0; i < vertices; i++) {
      parent[i] = i;
    }
  }
  
  void addEdge(int src, int dest, int cost) {
    edges[edgeCount].src = src;
    edges[edgeCount].dest = dest;
    edges[edgeCount].cost = cost;
    edgeCount++;
  }
  
  void kruskalMST() {
    sortEdges();
    
    cout << "\n=== Water Pipeline Network Layout (Kruskal) ===" << endl;
    cout << "Connection\t\tCost (in thousands)" << endl;
    
    int totalCost = 0;
    int edgesSelected = 0;
    
    for (int i = 0; i < edgeCount && edgesSelected < vertices - 1; i++) {
      int x = find(edges[i].src);
      int y = find(edges[i].dest);
      
      if (x != y) {
        cout << "House " << edges[i].src << " - House " << edges[i].dest << "\t\t" << edges[i].cost << endl;
        totalCost += edges[i].cost;
        unionSets(x, y);
        edgesSelected++;
      }
    }
    
    cout << "\nTotal Cost: " << totalCost << " thousands" << endl;
    cout << "Total Houses Connected: " << vertices << endl;
  }
};

int main() {
  int numHouses;
  
  cout << "=== Pimpri Chinchwad Municipal Corporation ===" << endl;
  cout << "=== Water Pipeline Network Planning ===" << endl;
  cout << "\nEnter number of houses: ";
  cin >> numHouses;
  
  PipelineNetwork network(numHouses);
  
  int numConnections;
  cout << "Enter number of possible pipeline connections: ";
  cin >> numConnections;
  
  cout << "\nEnter connections (house1 house2 cost):" << endl;
  for (int i = 0; i < numConnections; i++) {
    int h1, h2, cost;
    cin >> h1 >> h2 >> cost;
    network.addConnection(h1, h2, cost);
  }
  
  network.displayGraph();
  
  cout << "\n=== Using Prim's Algorithm ===" << endl;
  network.primMST();
  
  KruskalPipelineNetwork kruskalNetwork(numHouses);
  
  cout << "\nEnter same connections for Kruskal's algorithm:" << endl;
  for (int i = 0; i < numConnections; i++) {
    int h1, h2, cost;
    cin >> h1 >> h2 >> cost;
    kruskalNetwork.addEdge(h1, h2, cost);
  }
  
  cout << "\n=== Using Kruskal's Algorithm ===" << endl;
  kruskalNetwork.kruskalMST();
  
  return 0;
}