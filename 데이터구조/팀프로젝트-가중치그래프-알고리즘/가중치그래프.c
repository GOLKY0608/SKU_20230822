//===========================================
//===== 공통 구조체 및 전역 변수, 팀원 코드 통합 (김민철 담당) =====
//===========================================
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VTX 300
#define INF 999999

typedef struct
{
    int from; //출발 정점
    int to; //도착 정점
    int weight; //가중치
} Edge;

typedef struct
{
    Edge edges[(MAX_VTX * (MAX_VTX - 1)) / 2];
    int matrix[MAX_VTX][MAX_VTX];
    int nVtx;
} GraphType;

//randomCompleteWGraph 완전그래프 생성 방식, 저장 위치
void randomCompleteWGraph(GraphType* g, int* count, int nVtx)
{
    g->nVtx = nVtx;
    *count = 0; //정점 수 바뀔 때마다 초기화

    for (int i = 0; i < nVtx; i++)
    {
        for (int j = 0; j < nVtx; j++)
        {
            g->matrix[i][j] = 0;
        }
    }

    for (int i = 0; i < nVtx; i++)
    {
        for (int j = i + 1; j < nVtx; j++)
        {
            int w = rand() % 100 + 1;

            g->matrix[i][j] = w;
            g->matrix[j][i] = w;
            g->edges[*count] = (Edge){ i, j, w };
            (*count)++;
        }
    }
}

//==========================
//===== Kruskal MST (황지환 담당) =====
//==========================
//kruskal_init - parent 배열 초기화
void kruskal_init(int* parent, int V) {
    for (int i = 0; i < V; i++)
        parent[i] = i;
}

//kruskal_compare - qsort용 비교 함수
int kruskal_compare(const void* a, const void* b) {
    Edge* ea = (Edge*)a;
    Edge* eb = (Edge*)b;
    return ea->weight - eb->weight;
}

//kruskal_find - 경로 압축 포함 루트
int kruskal_find(int* parent, int x) {
    if (parent[x] != x)
        parent[x] = kruskal_find(parent, parent[x]);
    return parent[x];
}

//kruskal_union - 두 집합 합치기
void kruskal_union(int* parent, int x, int y) {
    int rootX = kruskal_find(parent, x);
    int rootY = kruskal_find(parent, y);
    if (rootX != rootY)
        parent[rootY] = rootX;
}

//kruskal_same - 같은 집합 여부 확인
int kruskal_same(int* parent, int x, int y) {
    return kruskal_find(parent, x) == kruskal_find(parent, y);
}

//kruskal - 전체 흐름, result 배열
int kruskal(GraphType* g, Edge* result, int count) {
    qsort(g->edges, count, sizeof(Edge), kruskal_compare);

    int parent[MAX_VTX];
    kruskal_init(parent, g->nVtx);

    int totalWeight = 0;
    int edgeCount = 0;

    for (int i = 0; i < count; i++) {
        int from = g->edges[i].from;
        int to = g->edges[i].to;
        int weight = g->edges[i].weight;

        if (!kruskal_same(parent, from, to)) {
            kruskal_union(parent, from, to);
            result[edgeCount++] = g->edges[i];
            totalWeight += weight;
        }

        if (edgeCount == g->nVtx - 1) break;
    }

    return totalWeight;
}

//======================
//===== Prim (이진희 담당) =====
//======================
//prim – key/parent/p_visited
int prim(GraphType* g, Edge* result)
{
    int key[MAX_VTX]; //최소 비용
    int parent[MAX_VTX];
    int p_visited[MAX_VTX];

    for (int i = 0; i < g->nVtx; i++) {
        key[i] = INF;
        p_visited[i] = 0;
        parent[i] = -1;
    }

    key[0] = 0;

    int totalWeight = 0;
    int edgeCount = 0;
    for (int i = 0; i < g->nVtx; i++) {
        int minVertex = -1;
        for (int next = 0; next < g->nVtx; next++) { //최소 가중치인 정점 찾기
            if (!p_visited[next] && (minVertex == -1 || key[next] < key[minVertex]))
                minVertex = next;
        }

        p_visited[minVertex] = 1;

        if (parent[minVertex] != -1) {
            result[edgeCount++] = (Edge){ parent[minVertex], minVertex, key[minVertex] };
            totalWeight += key[minVertex];
        }

        for (int next = 0; next < g->nVtx; next++) {
            if (!p_visited[next] && g->matrix[minVertex][next] != 0 && g->matrix[minVertex][next] < key[next]) {
                key[next] = g->matrix[minVertex][next];
                parent[next] = minVertex;
            }
        }
    }

    return totalWeight;
}

//============================
//===== Dijkstra & Floyd (김현우 담당) =====
//============================
//printGraph - INF 처리 방식
void printGraph(GraphType* g)
{
    printf("그래프 인접 행렬\n\n");

    for (int i = 0; i < g->nVtx; i++)
    {
        for (int j = 0; j < g->nVtx; j++)
        {
            if (g->matrix[i][j] == INF)
                printf(" INF");
            else
                printf("%4d", g->matrix[i][j]);
        }

        printf("\n");
    }

    printf("\n");
}

//floydWarshall - 경유지 갱신 방식
void floydWarshall(GraphType* g)
{
    int dist[MAX_VTX][MAX_VTX];

    for (int i = 0; i < g->nVtx; i++)
        for (int j = 0; j < g->nVtx; j++)
            dist[i][j] = g->matrix[i][j];

    for (int k = 0; k < g->nVtx; k++)
        for (int i = 0; i < g->nVtx; i++)
            for (int j = 0; j < g->nVtx; j++)
                if (dist[i][k] != INF && dist[k][j] != INF)
                    if (dist[i][j] > dist[i][k] + dist[k][j])
                        dist[i][j] = dist[i][k] + dist[k][j];

    printf("Floyd_Warshall 결과\n");

    for (int i = 0; i < g->nVtx; i++) {
        for (int j = 0; j < g->nVtx; j++) {
            if (dist[i][j] == INF)
                printf(" INF");
            else
                printf("%4d", dist[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

//getMinVertex - Dijkstra용 최소 정점 찾기
int getMinVertex(int dist[], int d_visited[], int nVtx)
{
    int min = INF;
    int minIndex = -1;

    for (int i = 0; i < nVtx; i++)
    {
        if (!d_visited[i] && dist[i] < min)
        {
            min = dist[i];
            minIndex = i;
        }
    }
    return minIndex;
}

//dijkstra - 전체 흐름
void dijkstra(GraphType* g, int start)
{
    int dist[MAX_VTX];
    int d_visited[MAX_VTX] = { 0 };

    for (int i = 0; i < g->nVtx; i++)
        dist[i] = INF;
    dist[start] = 0;

    for (int i = 0; i < g->nVtx; i++)
    {
        int minVertex = getMinVertex(dist, d_visited, g->nVtx);

        d_visited[minVertex] = 1;

        for (int next = 0; next < g->nVtx; next++)
        {
            if (!d_visited[next] && g->matrix[minVertex][next] != INF)
            {
                if (dist[next] > dist[minVertex] + g->matrix[minVertex][next])
                {
                    dist[next] = dist[minVertex] + g->matrix[minVertex][next];
                }
            }
        }
    }

    printf("Dijkstra 결과 (시작 정점: %d)\n", start);

    for (int i = 0; i < g->nVtx; i++)
        printf("  %d -> %d : %d\n", start, i, dist[i]);
    printf("\n");
}

//=========================
//===== main 함수 (김민철 담당) =====
//=========================
int main()
{
    srand(time(NULL));
    GraphType* g = (GraphType*)malloc(sizeof(GraphType));
    if (!g) return 1;

    Edge* result = (Edge*)malloc(sizeof(Edge) * MAX_VTX);
    if (!result) { free(g); return 1; }

    //예시 그래프 출력
    int countEx = 0;
    randomCompleteWGraph(g, &countEx, 5);

    printf("=== 예시 그래프 (정점 5개) ===\n");

    //인접 행렬 출력
    printf("2차원 배열 그래프 출력\n");
    for (int i = 0; i < g->nVtx; i++)
    {
        for (int j = 0; j < g->nVtx; j++)
            printf("%4d", g->matrix[i][j]);
        printf("\n");
    }
    printf("\n");

    //간선 목록 출력
    printf("2차원 배열 그래프 -> 1차원 배열 그래프로 변환\n");
    for (int i = 0; i < countEx; i++)
    {
        printf("  %d %d %d\n", g->edges[i].from, g->edges[i].to, g->edges[i].weight);
    }
    printf("\n");

    //Kruskal 예시 실행 + 종합 가중치 출력
    int kruskalEx = kruskal(g, result, countEx);
    printf("Kruskal MST\n");
    for (int i = 0; i < g->nVtx - 1; i++)
    {
        printf("  %d - %d: %d\n", result[i].from, result[i].to, result[i].weight);
    }
    printf("Kruskal 종합 가중치: %d\n\n", kruskalEx);

    //Prim 예시 실행 + 종합 가중치 출력
    int primEx = prim(g, result);
    printf("Prim MST\n");
    for (int i = 0; i < g->nVtx - 1; i++)
    {
        printf("  %d - %d: %d\n", result[i].from, result[i].to, result[i].weight);
    }
    printf("Prim 종합 가중치: %d\n\n", primEx);

    //Dijkstra 예시 실행
    dijkstra(g, 0);

    //Floyd 예시 실행
    floydWarshall(g);

    printf("================================\n");
    printf("============교재 프로젝트============\n\n");

    //=== MST 실행시간 측정 (Kruskal & Prim) ===
    FILE* fp1 = fopen("MST_result.csv", "w");
    fprintf(fp1, "nVtx,Kruskal,Prim\n");

    printf("=== MST 실행시간 측정 (Kruskal & Prim) ===\n");

    for (int n = 5; n <= 255; n += 10)
    {
        int count = 0;
        randomCompleteWGraph(g, &count, n);

        //Kruskal 실행시간 측정
        clock_t start = clock();
        kruskal(g, result, count);

        clock_t end = clock();
        double kruskalTime = (double)(end - start) / CLOCKS_PER_SEC;

        //Prim 실행시간 측정
        start = clock();
        prim(g, result);

        end = clock();
        double primTime = (double)(end - start) / CLOCKS_PER_SEC;

        printf("정점 %3d개 | Kruskal: %.6f초 | Prim: %.6f초\n", n, kruskalTime, primTime);
        fprintf(fp1, "%d,%.6f,%.6f\n", n, kruskalTime, primTime);
    }

    fclose(fp1);
    printf("MST_result.csv 저장 완료\n\n");

    //===== 최단경로 실행시간 측정 (Dijkstra & Floyd) =====
    FILE* fp2 = fopen("ShortestPath_result.csv", "w");
    fprintf(fp2, "nVtx,Dijkstra,Floyd\n");

    printf("=== 최단경로 실행시간 측정 (Dijkstra & Floyd) ===\n");

    for (int n = 5; n <= 255; n += 10)
    {
        int count = 0;
        randomCompleteWGraph(g, &count, n);

        //Dijkstra 실행시간 측정
        clock_t start = clock();
        dijkstra(g, 0);

        clock_t end = clock();
        double dijkstraTime = (double)(end - start) / CLOCKS_PER_SEC;

        //Floyd 실행시간 측정
        start = clock();
        floydWarshall(g);

        end = clock();
        double floydTime = (double)(end - start) / CLOCKS_PER_SEC;

        printf("정점 %3d개 | Dijkstra: %.6f초 | Floyd: %.6f초\n\n\n", n, dijkstraTime, floydTime);
        fprintf(fp2, "%d,%.6f,%.6f\n", n, dijkstraTime, floydTime);
    }

    fclose(fp2);
    printf("ShortestPath_result.csv 저장 완료\n\n");

    free(g);
    free(result);

    return 0;
}
