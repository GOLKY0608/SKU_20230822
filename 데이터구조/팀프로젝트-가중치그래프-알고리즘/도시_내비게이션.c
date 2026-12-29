#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CITIES 27
#define MAX_ADJ 12
#define INF 99999999
#define AVG_SPEED 100  // 평균 속도 100km/h

typedef struct { char* a, * b; int w; } Road;
typedef struct { int to; int d; } Edge;
typedef struct { char* name; double mult; char* desc; } CLevel;

const char* CITIES[] = {
    "인천", "파주", "서울", "춘천", "속초", "강릉",
    "수원", "이천", "원주", "태백",
    "서산", "천안", "충주", "안동", "포항",
    "대전", "구미", "울산",
    "군산", "전주", "남원", "진주", "창원", "부산",
    "대구", "광주", "목포"
};

const Road ROADS[] = {
    {"인천","서울",  48}, {"파주","서울",  42},
    {"서울","춘천",  82}, {"서울","수원",  42},
    {"서울","이천",  53}, {"서울","원주", 110},
    {"춘천","속초", 112}, {"춘천","강릉", 152},
    {"속초","강릉",  58}, {"강릉","태백",  70},
    {"수원","이천",  49}, {"수원","천안",  98},
    {"수원","서산", 120}, {"이천","원주",  72},
    {"이천","충주",  68}, {"원주","태백", 115},
    {"태백","안동", 120}, {"태백","포항", 168},
    {"서산","천안", 115}, {"서산","군산", 109},
    {"천안","대전",  82}, {"충주","대전", 113},
    {"충주","안동", 120}, {"대전","전주", 148},
    {"대전","구미", 112}, {"군산","전주",  44},
    {"전주","남원",  78}, {"남원","광주",  88},
    {"남원","진주", 108}, {"광주","목포",  68},
    {"안동","대구", 120}, {"안동","포항", 168},
    {"구미","대구",  32}, {"구미","포항", 109},
    {"대구","포항",  79}, {"대구","울산",  72},
    {"대구","창원", 115}, {"울산","부산",  60},
    {"울산","창원",  87}, {"창원","부산",  45},
    {"창원","진주",  75}, {"진주","부산",  82}
};

const int NROADS = sizeof(ROADS) / sizeof(ROADS[0]);

typedef struct {
    Edge adj[MAX_CITIES][MAX_ADJ];
    int adj_cnt[MAX_CITIES];
    int dist_table[MAX_CITIES][MAX_CITIES];
    double traffic[MAX_CITIES][MAX_CITIES];
    int fw_next[MAX_CITIES][MAX_CITIES];
    int fw_time[MAX_CITIES][MAX_CITIES];  // 정체 반영 소요 시간 (분)
    int fw_km[MAX_CITIES][MAX_CITIES];    // 실제 거리 (km)
    int fw_done;
} Graph;

const CLevel CONGESTION[4] = {
    {NULL,   0.0, NULL},
    {"약간", 1.5, "평소의 1.5배 소요"},
    {"보통", 2.5, "평소의 2.5배 소요"},
    {"심각", 4.0, "평소의 4.0배 소요"},
};

//====================
//===== 기본 함수 =====
//====================

int find_index(char* data) {
    for (int i = 0; i < MAX_CITIES; i++)
        if (strcmp(data, CITIES[i]) == 0) return i;
    return -1;
}

void init(Graph* g) {
    memset(g, 0, sizeof(*g));
    g->fw_done = 0;
    for (int i = 0; i < MAX_CITIES; i++)
        for (int j = 0; j < MAX_CITIES; j++)
            g->dist_table[i][j] = (i == j) ? 0 : INF;
    for (int i = 0; i < NROADS; i++) {
        int c1 = find_index(ROADS[i].a);
        int c2 = find_index(ROADS[i].b);
        int weight = ROADS[i].w;

        g->dist_table[c1][c2] = weight;
        g->dist_table[c2][c1] = weight;
        g->adj[c1][g->adj_cnt[c1]++] = (Edge){ c2, weight };
        g->adj[c2][g->adj_cnt[c2]++] = (Edge){ c1, weight };
    }
}

//========================
//===== 도시 선택 함수 =====
//========================

int pick_city(Graph* g) {
    char input[30];
    printf("출발 도시를 선택하세요\n");
    for (int i = 0; i < MAX_CITIES; i++) {
        printf("  %2d. %-10s", i + 1, CITIES[i]);
        if ((i + 1) % 5 == 0) printf("\n");
    }
    if (MAX_CITIES % 5) printf("\n");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;
    int atoi_result = atoi(input) - 1;
    int result = find_index(input);
    while (result == -1 && (atoi_result < 0 || atoi_result >= MAX_CITIES)) {
        printf("1 ~ 27 숫자 또는 도시 이름을 정확하게 입력하세요\n");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;
        atoi_result = atoi(input) - 1;
        result = find_index(input);
    }
    return (result != -1) ? result : atoi_result;
}

int pick_dest_city(Graph* g) {
    char input[30];
    printf("목적지 도시를 선택하세요\n");
    for (int i = 0; i < MAX_CITIES; i++) {
        printf("  %2d. %-10s", i + 1, CITIES[i]);
        if ((i + 1) % 5 == 0) printf("\n");
    }
    if (MAX_CITIES % 5) printf("\n");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;
    int atoi_result = atoi(input) - 1;
    int result = find_index(input);
    while (result == -1 && (atoi_result < 0 || atoi_result >= MAX_CITIES)) {
        printf("1 ~ 27 숫자 또는 도시 이름을 정확하게 입력하세요\n");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;
        atoi_result = atoi(input) - 1;
        result = find_index(input);
    }
    return (result != -1) ? result : atoi_result;
}

int pick_neighbor(Graph* g, int city) {
    char input[30];
    printf("연결되어 있는 도시\n");
    for (int i = 0; i < g->adj_cnt[city]; i++) {
        printf("  %2d. %-10s", i + 1, CITIES[g->adj[city][i].to]);
        if ((i + 1) % 5 == 0) printf("\n");
    }
    if (g->adj_cnt[city] % 5) printf("\n");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;
    int atoi_result = atoi(input) - 1;
    int result = -1;
    for (int i = 0; i < g->adj_cnt[city]; i++) {
        if (strcmp(input, CITIES[g->adj[city][i].to]) == 0) {
            result = i; break;
        }
    }
    while (result == -1 && (atoi_result < 0 || atoi_result >= g->adj_cnt[city])) {
        printf("1 ~ %d 숫자 또는 도시 이름을 정확하게 입력하세요\n", g->adj_cnt[city]);
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;
        atoi_result = atoi(input) - 1;
        result = -1;
        for (int i = 0; i < g->adj_cnt[city]; i++) {
            if (strcmp(input, CITIES[g->adj[city][i].to]) == 0) {
                result = i; break;
            }
        }
    }
    return (result != -1) ? g->adj[city][result].to : g->adj[city][atoi_result].to;}

double pick_level() {
    char input[30];
    int ncongestion = (int)(sizeof(CONGESTION) / sizeof(CONGESTION[0])) - 1;
    printf("정체 정도 선택\n");
    for (int i = 1; i <= ncongestion; i++) {
        printf("  %2d. %-10s", i, CONGESTION[i].name);
        if (i % 5 == 0) printf("\n");
    }
    printf("  %2d. %-10s\n", 0, "해제");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;
    int atoi_result = atoi(input);
    int result = -1;
    if (strcmp(input, "해제") == 0) result = 0;
    for (int i = 1; i <= ncongestion; i++) {
        if (strcmp(input, CONGESTION[i].name) == 0) { result = i; break; }
    }
    while (result == -1 && (atoi_result < 0 || atoi_result > ncongestion)) {
        printf("0 ~ %d 숫자 또는 정체 정도를 정확하게 입력하세요\n", ncongestion);
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;
        atoi_result = atoi(input);
        result = -1;
        if (strcmp(input, "해제") == 0) result = 0;
        for (int i = 1; i <= ncongestion; i++) {
            if (strcmp(input, CONGESTION[i].name) == 0) { result = i; break; }
        }
    }
    return result != -1 ? CONGESTION[result].mult : CONGESTION[atoi_result].mult;}

//========================
//===== 정체 설정 함수 =====
//========================

void set_traffic(Graph* g) {
    int city = pick_city(g);
    int city2 = pick_neighbor(g, city);
    double lvl = pick_level();
    if (lvl == 0.0 && g->traffic[city][city2] == 0.0) {
        printf("정체가 없는 구간입니다.\n\n");
        return;
    }
    g->traffic[city][city2] = lvl;
    g->traffic[city2][city] = lvl;
    g->fw_done = 0; // 정체 바뀌면 Floyd 재계산
    printf("정체 설정 완료!\n\n");
}

void random_set_traffic(Graph* g) {
    for (int i = 0; i < NROADS; i++) {
        if ((rand() % 100) >= 25) continue;
        int c1 = find_index(ROADS[i].a);
        int c2 = find_index(ROADS[i].b);
        int num = rand() % 100;
        double lvl = (num >= 90) ? CONGESTION[3].mult :
            (num >= 60) ? CONGESTION[2].mult : CONGESTION[1].mult;
        g->traffic[c1][c2] = lvl;
        g->traffic[c2][c1] = lvl;
    }
    g->fw_done = 0;
}

void clear_all_traffic(Graph* g) {
    memset(g->traffic, 0, sizeof(g->traffic));
    g->fw_done = 0;
}

//========================
//===== 정체 구간 출력 =====
//========================

void print_traffic_list(Graph* g) {
    printf("[ 현재 정체 구간 ]\n");
    int has_traffic = 0;
    for (int i = 0; i < NROADS; i++) {
        int c1 = find_index(ROADS[i].a);
        int c2 = find_index(ROADS[i].b);
        if (g->traffic[c1][c2] > 0.0) {
            printf("  %s <-> %s : %.1f배\n",
                CITIES[c1], CITIES[c2], g->traffic[c1][c2]);
            has_traffic = 1;
        }
    }
    if (!has_traffic) printf("  없음\n");
    printf("\n");
}

//========================
//===== 시간 출력 함수 =====
//========================

void print_time(int total_min) {
    int hour = total_min / 60;
    int min = total_min % 60;
    if (hour > 0)
        printf("예상 소요 시간: %d시간 %d분\n", hour, min);
    else
        printf("예상 소요 시간: %d분\n", min);
}

//==================
//===== Dijkstra =====
//==================

int getMinVertex(double dist[], int* visited) {
    double min = (double)INF;
    int minIndex = -1;
    for (int i = 0; i < MAX_CITIES; i++)
        if (!visited[i] && dist[i] < min) {
            min = dist[i];
            minIndex = i;
        }
    return minIndex;
}

void d_getPath(int prev[], int start, int end) {
    if (prev[end] == -1 && start != end) {
        printf("경로 없음\n");
        return;
    }
    int path[MAX_CITIES];
    int cnt = 0;
    int cur = end;
    while (cur != -1) {
        path[cnt++] = cur;
        cur = prev[cur];
    }
    for (int i = cnt - 1; i >= 0; i--) {
        printf("%s", CITIES[path[i]]);
        if (i > 0) printf(" -> ");
    }
    printf("\n");
}

void dijkstra(Graph* g, int start, int end) {
    double time_min[MAX_CITIES];  // 정체 반영 소요 시간 (분)
    int actual_km[MAX_CITIES];    // 실제 거리 (km)
    int visited[MAX_CITIES] = { 0 };
    int prev[MAX_CITIES];

    for (int i = 0; i < MAX_CITIES; i++) {
        time_min[i] = (double)INF;
        actual_km[i] = INF;
        prev[i] = -1;
    }
    time_min[start] = 0.0;
    actual_km[start] = 0;

    for (int i = 0; i < MAX_CITIES; i++) {
        int u = getMinVertex(time_min, visited);
        if (u == -1) break;
        visited[u] = 1;

        for (int v = 0; v < MAX_CITIES; v++) {
            if (!visited[v] && g->dist_table[u][v] != INF) {
                double mult = (g->traffic[u][v] > 0.0) ? g->traffic[u][v] : 1.0;
                int km = g->dist_table[u][v];
                double edge_time = (double)km / AVG_SPEED * 60.0 * mult;

                if (time_min[v] > time_min[u] + edge_time) {
                    time_min[v] = time_min[u] + edge_time;
                    actual_km[v] = actual_km[u] + km;
                    prev[v] = u;
                }
            }
        }
    }

    printf("\n[ Dijkstra 결과 ]\n");
    printf("출발: %s  ->  도착: %s\n", CITIES[start], CITIES[end]);

    if (time_min[end] >= (double)INF / 2) {
        printf("경로가 없습니다.\n\n");
        return;
    }

    printf("이동 거리: %dkm\n", actual_km[end]);
    print_time((int)time_min[end]);
    printf("경로: ");
    d_getPath(prev, start, end);
    printf("\n");
}

//=========================
//===== Floyd-Warshall =====
//=========================

void f_getPath(Graph* g, int start, int end) {
    if (g->fw_next[start][end] == -1) {
        printf("경로 없음\n");
        return;
    }
    int cur = start;
    printf("%s", CITIES[cur]);
    while (cur != end) {
        cur = g->fw_next[cur][end];
        printf(" -> %s", CITIES[cur]);
    }
    printf("\n");
}

void floydWarshall(Graph* g) {
    for (int i = 0; i < MAX_CITIES; i++)
        for (int j = 0; j < MAX_CITIES; j++) {
            if (i == j) {
                g->fw_time[i][j] = 0;
                g->fw_km[i][j] = 0;
                g->fw_next[i][j] = -1;
            }
            else if (g->dist_table[i][j] != INF) {
                double mult = (g->traffic[i][j] > 0.0) ? g->traffic[i][j] : 1.0;
                int km = g->dist_table[i][j];
                g->fw_time[i][j] = (int)((double)km / AVG_SPEED * 60.0 * mult);
                g->fw_km[i][j] = km;
                g->fw_next[i][j] = j;
            }
            else {
                g->fw_time[i][j] = INF;
                g->fw_km[i][j] = INF;
                g->fw_next[i][j] = -1;
            }
        }

    for (int k = 0; k < MAX_CITIES; k++)
        for (int i = 0; i < MAX_CITIES; i++)
            for (int j = 0; j < MAX_CITIES; j++)
                if (g->fw_time[i][k] != INF && g->fw_time[k][j] != INF)
                    if (g->fw_time[i][j] > g->fw_time[i][k] + g->fw_time[k][j]) {
                        g->fw_time[i][j] = g->fw_time[i][k] + g->fw_time[k][j];
                        g->fw_km[i][j] = g->fw_km[i][k] + g->fw_km[k][j];
                        g->fw_next[i][j] = g->fw_next[i][k];
                    }

    g->fw_done = 1;
    printf("Floyd-Warshall 계산 완료!\n\n");
}

//============================
//===== 1번 메뉴: 경로 탐색 =====
//============================
void do_navigate(Graph* g) {
    printf("\n=== 경로 탐색 ===\n");

    int start = pick_city(g);
    int end = pick_dest_city(g);

    if (start == end) {
        printf("출발지와 도착지가 같습니다.\n\n");
        return;
    }

    // 현재 정체 구간 출력
    print_traffic_list(g);

    // Dijkstra 실행
    dijkstra(g, start, end);
}

//============================================
//===== 4번 메뉴: 전체 도시 간 최단 거리 조회 =====
//============================================

void do_fw_query(Graph* g) {
    printf("\n=== 전체 도시 간 최단 거리 조회 ===\n");

    // Floyd 계산 안 했거나 정체 바뀐 경우 재계산
    if (!g->fw_done) {
        printf("Floyd-Warshall 계산 중...\n");
        floydWarshall(g);
    }

    char input[10];
    printf("조회 방식을 선택하세요\n");
    printf("  1. 특정 두 도시 간 최단 거리\n");
    printf("  2. 전체 도시 간 거리 행렬 출력\n");
    printf("선택: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;

    if (strcmp(input, "1") == 0) {
        int start = pick_city(g);
        int end = pick_dest_city(g);

        if (start == end) {
            printf("출발지와 도착지가 같습니다.\n\n");
            return;
        }

        printf("\n[ Floyd-Warshall 결과 ]\n");
        printf("출발: %s  ->  도착: %s\n", CITIES[start], CITIES[end]);

        if (g->fw_time[start][end] == INF) {
            printf("경로가 없습니다.\n\n");
            return;
        }
        printf("최단 거리: %dkm\n", g->fw_km[start][end]);
        print_time(g->fw_time[start][end]);
        printf("경로: ");
        f_getPath(g, start, end);
        printf("\n");
    }
    else if (strcmp(input, "2") == 0) {
        printf("\n[ 전체 도시 간 최단 거리 행렬 (km) ]\n");
        printf("  %-8s", "");
        for (int i = 0; i < MAX_CITIES; i++)
            printf("%5s", CITIES[i]);
        printf("\n");

        for (int i = 0; i < MAX_CITIES; i++) {
            printf("  %-8s", CITIES[i]);
            for (int j = 0; j < MAX_CITIES; j++) {
                if (g->fw_km[i][j] == INF)
                    printf("  INF");
                else
                    printf("%5d", g->fw_km[i][j]);
            }
            printf("\n");
        }
        printf("\n");
    }
    else {
        printf("잘못된 선택입니다.\n\n");
    }
}

//====================
//===== main 함수 =====
//====================

int main(void) {
    Graph* g = (Graph*)malloc(sizeof(Graph));
    if (!g) return 1;
    init(g);

    printf("==========================================================\n");
    printf("   한국 주요 도시 내비게이션 시스템\n");
    printf("   다익스트라 + 플로이드-워셜 | 정체 시뮬레이션\n");
    printf("==========================================================\n\n");

    char choice[8];
    for (;;) {
        printf("----------------------------------------------------------\n");
        print_traffic_list(g);
        printf("  1. 경로 탐색 (Dijkstra)\n");
        printf("  2. 정체 설정 / 해제\n");
        printf("  3. 모든 정체 해제\n");
        printf("  4. 전체 도시 간 최단 거리 조회 (Floyd-Warshall)\n");
        printf("  5. 랜덤 정체 시뮬레이션\n");
        printf("  6. 종료\n");
        printf("----------------------------------------------------------\n");
        printf("선택: ");
        fflush(stdout);

        if (!fgets(choice, sizeof(choice), stdin)) break;
        choice[strcspn(choice, "\r\n")] = 0;

        if (strcmp(choice, "1") == 0)
            do_navigate(g);
        else if (strcmp(choice, "2") == 0)
            set_traffic(g);
        else if (strcmp(choice, "3") == 0) {
            clear_all_traffic(g);
            printf("  모든 정체 해제 완료\n\n");
        }
        else if (strcmp(choice, "4") == 0)
            do_fw_query(g);
        else if (strcmp(choice, "5") == 0) {
            random_set_traffic(g);
            printf("  랜덤 정체 시뮬레이션 완료\n\n");
        }
        else if (strcmp(choice, "6") == 0) {
            printf("  종료합니다.\n");
            break;
        }
        else
            printf("  잘못된 선택입니다.\n\n");
    }

    free(g);
    return 0;
}
