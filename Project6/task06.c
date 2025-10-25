#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100
#define SPARSE_EDGES 100
#define DENSE_EDGES 4000

typedef struct Node {
    int v;
    struct Node* next;
} Node;

typedef struct {
    int adjMatrix[N][N];
    Node* adjList[N];
} Graph;

int matrixInsertCompare, listInsertCompare;
int matrixCheckCompare, listCheckCompare;
int matrixAdjCompare, listAdjCompare;

Graph* createGraph() {
    Graph* g = (Graph*)malloc(sizeof(Graph));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) g->adjMatrix[i][j] = 0;
        g->adjList[i] = NULL;
    }
    return g;
}

void addEdgeMatrix(Graph* g, int u, int v) {
    matrixInsertCompare++;
    g->adjMatrix[u][v] = 1;
    g->adjMatrix[v][u] = 1;
}

void addEdgeList(Graph* g, int u, int v) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->v = v;
    newNode->next = g->adjList[u];
    g->adjList[u] = newNode;
    newNode = (Node*)malloc(sizeof(Node));
    newNode->v = u;
    newNode->next = g->adjList[v];
    g->adjList[v] = newNode;
    listInsertCompare += 2;
}

int isConnectedMatrix(Graph* g, int u, int v) {
    matrixCheckCompare++;
    return g->adjMatrix[u][v];
}

int isConnectedList(Graph* g, int u, int v) {
    Node* cur = g->adjList[u];
    while (cur) {
        listCheckCompare++;
        if (cur->v == v) return 1;
        cur = cur->next;
    }
    return 0;
}

void printAdjMatrix(Graph* g, int u) {
    for (int i = 0; i < N; i++) {
        matrixAdjCompare++;
        if (g->adjMatrix[u][i]);
    }
}

void printAdjList(Graph* g, int u) {
    Node* cur = g->adjList[u];
    while (cur) {
        listAdjCompare++;
        cur = cur->next;
    }
}

void generateRandomEdges(int edges, int (*edgeList)[2]) {
    int cnt = 0;
    while (cnt < edges) {
        int u = rand() % N;
        int v = rand() % N;
        if (u == v) continue;
        int dup = 0;
        for (int i = 0; i < cnt; i++) {
            if ((edgeList[i][0] == u && edgeList[i][1] == v) ||
                (edgeList[i][0] == v && edgeList[i][1] == u)) {
                dup = 1;
                break;
            }
        }
        if (!dup) {
            edgeList[cnt][0] = u;
            edgeList[cnt][1] = v;
            cnt++;
        }
    }
}

size_t getMatrixMemory() {
    return sizeof(int) * N * N;
}

size_t getListMemory(Graph* g) {
    size_t total = sizeof(Node*) * N;
    for (int i = 0; i < N; i++) {
        Node* cur = g->adjList[i];
        while (cur) {
            total += sizeof(Node);
            cur = cur->next;
        }
    }
    return total;
}

void testGraph(int edges, int useMatrix) {
    Graph* g = createGraph();
    int (*edgeList)[2] = malloc(sizeof(int) * 2 * edges);
    generateRandomEdges(edges, edgeList);

    if (useMatrix) {
        for (int i = 0; i < edges; i++) addEdgeMatrix(g, edgeList[i][0], edgeList[i][1]);
        for (int i = 0; i < 1000; i++) isConnectedMatrix(g, rand() % N, rand() % N);
        for (int i = 0; i < 1000; i++) printAdjMatrix(g, rand() % N);
        printf("메모리 %zu Bytes\n", getMatrixMemory());
        printf("간선 삽입/삭제 비교 %d번\n", matrixInsertCompare);
        printf("두 정점의 연결 확인 비교 %d번\n", matrixCheckCompare);
        printf("한 노드의 인접 노드 출력 비교 %d번\n", matrixAdjCompare);
    }
    else {
        for (int i = 0; i < edges; i++) addEdgeList(g, edgeList[i][0], edgeList[i][1]);
        for (int i = 0; i < 1000; i++) isConnectedList(g, rand() % N, rand() % N);
        for (int i = 0; i < 1000; i++) printAdjList(g, rand() % N);
        printf("메모리 %zu Bytes\n", getListMemory(g));
        printf("간선 삽입/삭제 비교 %d번\n", listInsertCompare);
        printf("두 정점의 연결 확인 비교 %d번\n", listCheckCompare);
        printf("한 노드의 인접 노드 출력 비교 %d번\n", listAdjCompare);
    }

    free(edgeList);
}

int main() {
    srand((unsigned)time(NULL));
    printf("케이스 1: 희소그래프-인접행렬\n");
    testGraph(SPARSE_EDGES, 1);
    printf("\n케이스 2: 희소그래프-인접리스트\n");
    testGraph(SPARSE_EDGES, 0);
    printf("\n케이스 3: 밀집그래프-인접행렬\n");
    testGraph(DENSE_EDGES, 1);
    printf("\n케이스 4: 밀집그래프-인접리스트\n");
    testGraph(DENSE_EDGES, 0);
    return 0;
}
