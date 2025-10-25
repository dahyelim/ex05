#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 100 // 정점 개수
#define SPARSE_EDGES 100
#define DENSE_EDGES 4000

// ========================== 구조체 정의 ==========================
typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

typedef struct {
    Node* head[V];
} AdjListGraph;

typedef struct {
    int matrix[V][V];
} AdjMatrixGraph;

// ========================== 함수 선언 ==========================
void initAdjMatrix(AdjMatrixGraph* g);
void initAdjList(AdjListGraph* g);
void addEdgeMatrix(AdjMatrixGraph* g, int u, int v, int* comparisons);
void addEdgeList(AdjListGraph* g, int u, int v, int* comparisons);
void removeEdgeMatrix(AdjMatrixGraph* g, int u, int v, int* comparisons);
void removeEdgeList(AdjListGraph* g, int u, int v, int* comparisons);
int isConnectedMatrix(AdjMatrixGraph* g, int u, int v, int* comparisons);
int isConnectedList(AdjListGraph* g, int u, int v, int* comparisons);
void printAdjacentMatrix(AdjMatrixGraph* g, int u, int* comparisons);
void printAdjacentList(AdjListGraph* g, int u, int* comparisons);
void generateRandomEdges(int edges[][2], int edgeCount);
size_t estimateMatrixMemory();
size_t estimateListMemory(AdjListGraph* g);

// ========================== 함수 구현 ==========================
void initAdjMatrix(AdjMatrixGraph* g) {
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            g->matrix[i][j] = 0;
}

void initAdjList(AdjListGraph* g) {
    for (int i = 0; i < V; i++)
        g->head[i] = NULL;
}

void addEdgeMatrix(AdjMatrixGraph* g, int u, int v, int* comparisons) {
    (*comparisons)++;
    g->matrix[u][v] = 1;
    g->matrix[v][u] = 1;
}

void addEdgeList(AdjListGraph* g, int u, int v, int* comparisons) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->vertex = v;
    newNode->next = g->head[u];
    g->head[u] = newNode;

    newNode = (Node*)malloc(sizeof(Node));
    newNode->vertex = u;
    newNode->next = g->head[v];
    g->head[v] = newNode;

    (*comparisons)++;
}

void removeEdgeMatrix(AdjMatrixGraph* g, int u, int v, int* comparisons) {
    (*comparisons)++;
    g->matrix[u][v] = 0;
    g->matrix[v][u] = 0;
}

void removeEdgeList(AdjListGraph* g, int u, int v, int* comparisons) {
    Node* curr = g->head[u], * prev = NULL;
    while (curr) {
        (*comparisons)++;
        if (curr->vertex == v) {
            if (prev) prev->next = curr->next;
            else g->head[u] = curr->next;
            free(curr);
            break;
        }
        prev = curr;
        curr = curr->next;
    }
    // 반대 방향도 제거
    curr = g->head[v]; prev = NULL;
    while (curr) {
        (*comparisons)++;
        if (curr->vertex == u) {
            if (prev) prev->next = curr->next;
            else g->head[v] = curr->next;
            free(curr);
            break;
        }
        prev = curr;
        curr = curr->next;
    }
}

int isConnectedMatrix(AdjMatrixGraph* g, int u, int v, int* comparisons) {
    (*comparisons)++;
    return g->matrix[u][v];
}

int isConnectedList(AdjListGraph* g, int u, int v, int* comparisons) {
    Node* curr = g->head[u];
    while (curr) {
        (*comparisons)++;
        if (curr->vertex == v)
            return 1;
        curr = curr->next;
    }
    return 0;
}

void printAdjacentMatrix(AdjMatrixGraph* g, int u, int* comparisons) {
    for (int i = 0; i < V; i++) {
        (*comparisons)++;
        if (g->matrix[u][i])
            printf("%d ", i);
    }
    printf("\n");
}

void printAdjacentList(AdjListGraph* g, int u, int* comparisons) {
    Node* curr = g->head[u];
    while (curr) {
        (*comparisons)++;
        printf("%d ", curr->vertex);
        curr = curr->next;
    }
    printf("\n");
}

void generateRandomEdges(int edges[][2], int edgeCount) {
    int count = 0;
    while (count < edgeCount) {
        int u = rand() % V;
        int v = rand() % V;
        if (u != v) {
            edges[count][0] = u;
            edges[count][1] = v;
            count++;
        }
    }
}

size_t estimateMatrixMemory() {
    return sizeof(int) * V * V;
}

size_t estimateListMemory(AdjListGraph* g) {
    size_t mem = sizeof(AdjListGraph);
    for (int i = 0; i < V; i++) {
        Node* curr = g->head[i];
        while (curr) {
            mem += sizeof(Node);
            curr = curr->next;
        }
    }
    return mem;
}

// ========================== 메인 함수 ==========================
int main() {
    srand((unsigned)time(NULL));

    int comparisons;
    int edges[4000][2];

    // ===== 1. 희소그래프 - 인접행렬 =====
    AdjMatrixGraph sm;
    initAdjMatrix(&sm);
    generateRandomEdges(edges, SPARSE_EDGES);
    comparisons = 0;
    for (int i = 0; i < SPARSE_EDGES; i++)
        addEdgeMatrix(&sm, edges[i][0], edges[i][1], &comparisons);
    printf("케이스 1: 희소그래프-인접행렬\n");
    printf("메모리 사용: %zu bytes\n", estimateMatrixMemory());
    printf("간선 삽입/삭제 비교: %d\n", comparisons);
    comparisons = 0;
    isConnectedMatrix(&sm, 1, 2, &comparisons);
    printf("두 정점 연결 확인 비교: %d\n", comparisons);
    comparisons = 0;
    printAdjacentMatrix(&sm, 0, &comparisons);
    printf("인접 노드 출력 비교: %d\n\n", comparisons);

    // ===== 2. 희소그래프 - 인접리스트 =====
    AdjListGraph sl;
    initAdjList(&sl);
    generateRandomEdges(edges, SPARSE_EDGES);
    comparisons = 0;
    for (int i = 0; i < SPARSE_EDGES; i++)
        addEdgeList(&sl, edges[i][0], edges[i][1], &comparisons);
    printf("케이스 2: 희소그래프-인접리스트\n");
    printf("메모리 사용: %zu bytes\n", estimateListMemory(&sl));
    printf("간선 삽입/삭제 비교: %d\n", comparisons);
    comparisons = 0;
    isConnectedList(&sl, 1, 2, &comparisons);
    printf("두 정점 연결 확인 비교: %d\n", comparisons);
    comparisons = 0;
    printAdjacentList(&sl, 0, &comparisons);
    printf("인접 노드 출력 비교: %d\n\n", comparisons);

    // ===== 3. 밀집그래프 - 인접행렬 =====
    AdjMatrixGraph dm;
    initAdjMatrix(&dm);
    generateRandomEdges(edges, DENSE_EDGES);
    comparisons = 0;
    for (int i = 0; i < DENSE_EDGES; i++)
        addEdgeMatrix(&dm, edges[i][0], edges[i][1], &comparisons);
    printf("케이스 3: 밀집그래프-인접행렬\n");
    printf("메모리 사용: %zu bytes\n", estimateMatrixMemory());
    printf("간선 삽입/삭제 비교: %d\n", comparisons);
    comparisons = 0;
    isConnectedMatrix(&dm, 1, 2, &comparisons);
    printf("두 정점 연결 확인 비교: %d\n", comparisons);
    comparisons = 0;
    printAdjacentMatrix(&dm, 0, &comparisons);
    printf("인접 노드 출력 비교: %d\n\n", comparisons);

    // ===== 4. 밀집그래프 - 인접리스트 =====
    AdjListGraph dl;
    initAdjList(&dl);
    generateRandomEdges(edges, DENSE_EDGES);
    comparisons = 0;
    for (int i = 0; i < DENSE_EDGES; i++)
        addEdgeList(&dl, edges[i][0], edges[i][1], &comparisons);
    printf("케이스 4: 밀집그래프-인접리스트\n");
    printf("메모리 사용: %zu bytes\n", estimateListMemory(&dl));
    printf("간선 삽입/삭제 비교: %d\n", comparisons);
    comparisons = 0;
    isConnectedList(&dl, 1, 2, &comparisons);
    printf("두 정점 연결 확인 비교: %d\n", comparisons);
    comparisons = 0;
    printAdjacentList(&dl, 0, &comparisons);
    printf("인접 노드 출력 비교: %d\n\n", comparisons);

    return 0;
}
