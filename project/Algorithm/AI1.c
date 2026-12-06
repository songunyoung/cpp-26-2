#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

typedef struct {
    int w;
    int v;
    double vPw;
} item;

// 전역 변수
int n, C;
item Items[100000];
int vPwDex[100000];
int tmp[100000];

// 그리디용 머지소트 (가성비 vPw 기준 내림차순 정렬)
void merge(int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (Items[vPwDex[i]].vPw >= Items[vPwDex[j]].vPw) { // 내림차순 수정
            tmp[k++] = vPwDex[i++];
        } else {
            tmp[k++] = vPwDex[j++];
        }
    }

    while (i <= mid) tmp[k++] = vPwDex[i++];
    while (j <= right) tmp[k++] = vPwDex[j++];

    for (int idx = left; idx <= right; idx++) {
        vPwDex[idx] = tmp[idx];
    }
}

void merge_sort(int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    merge_sort(left, mid);
    merge_sort(mid + 1, right);
    merge(left, mid, right);
}

int Max2(int a, int b) {
    return (a > b) ? a : b;
}

// 1. 그리디 알고리즘
int GRal(void) {
    int value = 0;
    int capacity = C;
    for (int j = 0; j < n; ++j) {
        int idx = vPwDex[j];
        if (capacity >= Items[idx].w) {
            value += Items[idx].v;
            capacity -= Items[idx].w;
        }
    }
    return value;
}

// 2. 동적계획 알고리즘 (1차원 배열 최적화로 메모리 절약 및 속도 향상)
int DPal(void) {
    // n=100000, C가 클 경우 2차원 배열은 메모리 초과(수십 GB)가 발생하므로 1차원 DP 사용
    int *dp = (int *)calloc((size_t)(C + 1), sizeof(int));
    if (dp == NULL) {
        printf("DP 메모리 할당 실패\n");
        return -1;
    }

    for (int i = 0; i < n; ++i) {
        int w = Items[i].w;
        int v = Items[i].v;
        for (int c = C; c >= w; --c) {
            if (dp[c - w] + v > dp[c]) {
                dp[c] = dp[c - w] + v;
            }
        }
    }

    int ans = dp[C];
    free(dp);
    return ans;
}

// 3. 비재귀 분기한정법 (스택 기반 DFS + 노드 수 카운트)
typedef struct {
    int level; // 정렬된 vPwDex 기준 인덱스 (0 ~ n)
    int iv;    // 현재 가치
    int iw;    // 현재 무게
} BaBNode;

long long bab_nodes = 0; // 탐색한 총 노드 수

// 가성비 순으로 정렬된 배열(vPwDex)을 기준으로 상한값(Bound) 계산
double calcBound(int level, int iv, int iw) {
    if (iw >= C) return (double)iv;
    double bound = (double)iv;
    int rem = C - iw;

    for (int j = level; j < n && rem > 0; ++j) {
        int idx = vPwDex[j];
        if (Items[idx].w <= rem) {
            rem -= Items[idx].w;
            bound += (double)Items[idx].v;
        } else {
            bound += Items[idx].vPw * (double)rem;
            break;
        }
    }
    return bound;
}

int BaB_Iterative(int initialBest) {
    int bestValue = initialBest; // 그리디 해를 초기 하한값으로 설정하여 가지치기 극대화
    bab_nodes = 0;

    int stackCap = n + 5;
    BaBNode *stack = (BaBNode *)malloc((size_t)stackCap * sizeof(BaBNode));
    if (!stack) exit(1);

    int top = 0;
    stack[top++] = (BaBNode){0, 0, 0}; // 루트 노드 푸시
    bab_nodes++;

    while (top > 0) {
        BaBNode curr = stack[--top];

        if (curr.level == n) {
            if (curr.iv > bestValue) bestValue = curr.iv;
            continue;
        }

        // 현재 노드의 상한값이 현재 최고 가치보다 작거나 같으면 가지치기
        if (calcBound(curr.level, curr.iv, curr.iw) <= (double)bestValue) {
            continue;
        }

        int idx = vPwDex[curr.level];
        int nextLevel = curr.level + 1;

        // 스택은 LIFO이므로 '넣는 경우'를 나중에 푸시하여 먼저 탐색하게 함
        // 1) 물건을 넣지 않는 경우
        if (calcBound(nextLevel, curr.iv, curr.iw) > (double)bestValue) {
            stack[top++] = (BaBNode){nextLevel, curr.iv, curr.iw};
            bab_nodes++;
        }

        // 2) 물건을 넣는 경우 (무게 초과 검사)
        if (curr.iw + Items[idx].w <= C) {
            int nextV = curr.iv + Items[idx].v;
            int nextW = curr.iw + Items[idx].w;
            if (nextV > bestValue) bestValue = nextV;

            if (calcBound(nextLevel, nextV, nextW) > (double)bestValue) {
                stack[top++] = (BaBNode){nextLevel, nextV, nextW};
                bab_nodes++;
            }
        }
    }

    free(stack);
    return bestValue;
}

// 4-1. 기본 유전 알고리즘 (GA Basic)
int GNal_Basic(void) {
    int genomN = 50;      // 개체군 크기 고정 (n=100000일 때 메모리/속도 안정화)
    int maxGen = 100;     // 최대 세대 수
    int bestOverall = 0;

    bool **pool = (bool **)malloc((size_t)genomN * sizeof(bool *));
    bool **pool2 = (bool **)malloc((size_t)genomN * sizeof(bool *));
    long long *fits = (long long *)calloc((size_t)genomN, sizeof(long long));

    for (int i = 0; i < genomN; ++i) {
        pool[i] = (bool *)calloc((size_t)n, sizeof(bool));
        pool2[i] = (bool *)calloc((size_t)n, sizeof(bool));
    }

    // 초기 해집단 생성 (무게 초과를 피하기 위해 확률적으로 담음)
    for (int i = 0; i < genomN; ++i) {
        int curW = 0;
        for (int j = 0; j < n; ++j) {
            if ((rand() % 2 == 1) && (curW + Items[j].w <= C)) {
                pool[i][j] = true;
                curW += Items[j].w;
            }
        }
    }

    for (int gen = 0; gen < maxGen; ++gen) {
        long long fitsum = 0;
        for (int i = 0; i < genomN; ++i) {
            long long vSum = 0, wSum = 0;
            for (int j = 0; j < n; ++j) {
                if (pool[i][j]) {
                    vSum += Items[j].v;
                    wSum += Items[j].w;
                    if (wSum > C) {
                        vSum = 0; // 용량 초과 시 페널티
                        break;
                    }
                }
            }
            fits[i] = vSum;
            fitsum += vSum;
            if (vSum > bestOverall) bestOverall = (int)vSum;
        }

        // 룰렛 휠 선택 (fitsum이 0이면 무작위 선택)
        for (int i = 0; i < genomN; ++i) {
            int selected = 0;
            if (fitsum > 0) {
                long long luck = ((long long)rand() * RAND_MAX + rand()) % fitsum;
                for (int j = 0; j < genomN; ++j) {
                    luck -= fits[j];
                    if (luck < 0) {
                        selected = j;
                        break;
                    }
                }
            } else {
                selected = rand() % genomN;
            }
            for (int k = 0; k < n; ++k) pool2[i][k] = pool[selected][k];
        }

        // 일점 교차 (Crossover)
        for (int i = 0; i + 1 < genomN; i += 2) {
            int point = rand() % n;
            for (int j = 0; j < n; ++j) {
                if (j < point) {
                    pool[i][j] = pool2[i][j];
                    pool[i + 1][j] = pool2[i + 1][j];
                } else {
                    pool[i][j] = pool2[i + 1][j];
                    pool[i + 1][j] = pool2[i][j];
                }
            }
        }

        // 돌연변이 (Mutation)
        for (int i = 0; i < genomN; ++i) {
            int mutIdx = rand() % n;
            pool[i][mutIdx] = !pool[i][mutIdx];
        }
    }

    for (int i = 0; i < genomN; ++i) {
        free(pool[i]);
        free(pool2[i]);
    }
    free(pool);
    free(pool2);
    free(fits);

    return bestOverall;
}

// 그리디 수리(Repair) 연산: 용량 초과 시 가성비 낮은 순으로 제거 후, 남은 공간에 가성비 높은 순으로 채움
int repairGreedy(bool *chrom) {
    int totalW = 0, totalV = 0;
    for (int j = 0; j < n; ++j) {
        if (chrom[j]) {
            totalW += Items[j].w;
            totalV += Items[j].v;
        }
    }

    // 1. 용량 초과 시 가성비 낮은 물건(vPwDex 뒤쪽)부터 제거
    for (int j = n - 1; j >= 0 && totalW > C; --j) {
        int idx = vPwDex[j];
        if (chrom[idx]) {
            chrom[idx] = false;
            totalW -= Items[idx].w;
            totalV -= Items[idx].v;
        }
    }

    // 2. 남은 용량이 있으면 가성비 높은 물건(vPwDex 앞쪽)부터 추가 삽입
    for (int j = 0; j < n; ++j) {
        int idx = vPwDex[j];
        if (!chrom[idx] && totalW + Items[idx].w <= C) {
            chrom[idx] = true;
            totalW += Items[idx].w;
            totalV += Items[idx].v;
        }
    }
    return totalV;
}

// 4-2. 유전 알고리즘 + 그리디 하이브리드 (GA + Greedy)
int GNal_Greedy(void) {
    int genomN = 50;
    int maxGen = 100;
    int bestOverall = 0;

    bool **pool = (bool **)malloc((size_t)genomN * sizeof(bool *));
    bool **pool2 = (bool **)malloc((size_t)genomN * sizeof(bool *));
    long long *fits = (long long *)calloc((size_t)genomN, sizeof(long long));

    for (int i = 0; i < genomN; ++i) {
        pool[i] = (bool *)calloc((size_t)n, sizeof(bool));
        pool2[i] = (bool *)calloc((size_t)n, sizeof(bool));
    }

    // 초기 해집단 생성: 0번 개체는 순수 그리디 해로 시딩, 나머지는 무작위 생성 후 그리디 수리
    for (int j = 0; j < n; ++j) pool[0][j] = false;
    repairGreedy(pool[0]);

    for (int i = 1; i < genomN; ++i) {
        for (int j = 0; j < n; ++j) {
            pool[i][j] = (rand() % 2 == 1);
        }
        repairGreedy(pool[i]);
    }

    for (int gen = 0; gen < maxGen; ++gen) {
        long long fitsum = 0;
        int bestIdx = 0;

        for (int i = 0; i < genomN; ++i) {
            int val = repairGreedy(pool[i]); // 모든 개체를 유효한 그리디 보정 해로 유지
            fits[i] = val;
            fitsum += val;
            if (val > bestOverall) {
                bestOverall = val;
            }
            if (fits[i] > fits[bestIdx]) {
                bestIdx = i;
            }
        }

        // 엘리트 보존 (0번 자리에 현재 세대 최고 해 보존)
        for (int k = 0; k < n; ++k) pool2[0][k] = pool[bestIdx][k];

        // 룰렛 휠 선택
        for (int i = 1; i < genomN; ++i) {
            int selected = 0;
            if (fitsum > 0) {
                long long luck = ((long long)rand() * RAND_MAX + rand()) % fitsum;
                for (int j = 0; j < genomN; ++j) {
                    luck -= fits[j];
                    if (luck < 0) {
                        selected = j;
                        break;
                    }
                }
            }
            for (int k = 0; k < n; ++k) pool2[i][k] = pool[selected][k];
        }

        // 교차 (엘리트인 0번 개체는 보호하기 위해 1번부터 교차)
        for (int k = 0; k < n; ++k) pool[0][k] = pool2[0][k];
        for (int i = 1; i + 1 < genomN; i += 2) {
            int point = rand() % n;
            for (int j = 0; j < n; ++j) {
                if (j < point) {
                    pool[i][j] = pool2[i][j];
                    pool[i + 1][j] = pool2[i + 1][j];
                } else {
                    pool[i][j] = pool2[i + 1][j];
                    pool[i + 1][j] = pool2[i][j];
                }
            }
        }

        // 돌연변이 (엘리트 0번 제외)
        for (int i = 1; i < genomN; ++i) {
            int mutIdx = rand() % n;
            pool[i][mutIdx] = !pool[i][mutIdx];
        }
    }

    for (int i = 0; i < genomN; ++i) {
        free(pool[i]);
        free(pool2[i]);
    }
    free(pool);
    free(pool2);
    free(fits);

    return bestOverall;
}

double elapsed_seconds(struct timespec start, struct timespec end) {
    return (double)(end.tv_sec - start.tv_sec) + (double)(end.tv_nsec - start.tv_nsec) / 1e9;
}

int main(void) {
    srand((unsigned int)time(NULL));
    struct timespec t_start, t_end;
    double times[5][4]; // 5가지 알고리즘 / 4개 파일

    char fileName[4][50] = {"knap_n100.txt", "knap_n1000.txt", "knap_n10000.txt", "knap_n100000.txt"};
    char alName[5][50] = {"그리디", "동적계획(DP)", "분기한정(비재귀)", "GA(기본)", "GA+그리디"};

    for (int idx = 0; idx < 4; ++idx) {
        FILE *fp = fopen(fileName[idx], "r");
        if (fp == NULL) {
            perror("파일 열기 실패");
            return 1;
        }

        if (fscanf(fp, "%d %d", &n, &C) != 2) {
            fclose(fp);
            return 1;
        }

        for (int j = 0; j < n; ++j) {
            if (fscanf(fp, "%d %d", &Items[j].w, &Items[j].v) != 2) {
                fclose(fp);
                return 1;
            }
            Items[j].vPw = (Items[j].w != 0) ? ((double)Items[j].v / (double)Items[j].w) : 0.0;
            vPwDex[j] = j;
        }
        fclose(fp);

        // 그리디 및 분기한정을 위한 가성비 내림차순 정렬 수행
        merge_sort(0, n - 1);

        printf("\n==================================================\n");
        printf("파일명: %s (n = %d, C = %d)\n", fileName[idx], n, C);
        printf("==================================================\n");

        // 1. 그리디 실행
        clock_gettime(CLOCK_MONOTONIC, &t_start);
        int greedyVal = GRal();
        clock_gettime(CLOCK_MONOTONIC, &t_end);
        times[0][idx] = elapsed_seconds(t_start, t_end);

        // 2. 동적계획(DP) 실행 -> 최적값 도출
        clock_gettime(CLOCK_MONOTONIC, &t_start);
        int optVal = DPal();
        clock_gettime(CLOCK_MONOTONIC, &t_end);
        times[1][idx] = elapsed_seconds(t_start, t_end);

        // 기본 요약 출력 (C값, 그리디 값, 최적값, DP 시간)
        printf("[기본 요약] C값: %d | 그리디 값: %d | 최적값(DP): %d\n", C, greedyVal, optVal);
        printf(" - 그리디 수행시간      : %.6f 초\n", times[0][idx]);
        printf(" - 동적계획(DP) 수행시간: %.6f 초\n\n", times[1][idx]);

        // 3. 비재귀 분기한정 실행 (노드 수 및 시간 출력)
        clock_gettime(CLOCK_MONOTONIC, &t_start);
        int babVal = BaB_Iterative(greedyVal); // 그리디 값을 초기 하한으로 전달
        clock_gettime(CLOCK_MONOTONIC, &t_end);
        times[2][idx] = elapsed_seconds(t_start, t_end);
        printf("[분기한정(비재귀)] 최적값: %d | 탐색 노드 수: %lld 개 | 수행시간: %.6f 초\n\n",
               babVal, bab_nodes, times[2][idx]);

        // 4. GA(기본) 실행 (평균 최고가치, 오차%, 시간 출력 - 3회 반복 평균)
        int gaRuns = 3;
        long long gaBasicSum = 0;
        double gaBasicTimeSum = 0.0;
        for (int r = 0; r < gaRuns; ++r) {
            clock_gettime(CLOCK_MONOTONIC, &t_start);
            gaBasicSum += GNal_Basic();
            clock_gettime(CLOCK_MONOTONIC, &t_end);
            gaBasicTimeSum += elapsed_seconds(t_start, t_end);
        }
        double avgGaBasic = (double)gaBasicSum / gaRuns;
        double errGaBasic = (optVal > 0) ? ((optVal - avgGaBasic) / (double)optVal) * 100.0 : 0.0;
        times[3][idx] = gaBasicTimeSum / gaRuns;
        printf("[GA (기본)] 평균 최고가치: %.2f | 오차율: %.2f%% | 평균 수행시간: %.6f 초\n",
               avgGaBasic, errGaBasic, times[3][idx]);

        // 5. GA + 그리디 실행 (평균 최고가치, 오차%, 시간 출력 - 3회 반복 평균)
        long long gaGreedySum = 0;
        double gaGreedyTimeSum = 0.0;
        for (int r = 0; r < gaRuns; ++r) {
            clock_gettime(CLOCK_MONOTONIC, &t_start);
            gaGreedySum += GNal_Greedy();
            clock_gettime(CLOCK_MONOTONIC, &t_end);
            gaGreedyTimeSum += elapsed_seconds(t_start, t_end);
        }
        double avgGaGreedy = (double)gaGreedySum / gaRuns;
        double errGaGreedy = (optVal > 0) ? ((optVal - avgGaGreedy) / (double)optVal) * 100.0 : 0.0;
        times[4][idx] = gaGreedyTimeSum / gaRuns;
        printf("[GA+그리디] 평균 최고가치: %.2f | 오차율: %.2f%% | 평균 수행시간: %.6f 초\n",
               avgGaGreedy, errGaGreedy, times[4][idx]);
    }

    printf("\n=== 알고리즘별 수행시간 요약 배열 (초) ===\n");
    for (int i = 0; i < 5; i++) {
        printf("%-18s: {", alName[i]);
        for (int j = 0; j < 4; j++) {
            printf(" %.6f%s", times[i][j], (j < 3) ? "," : "");
        }
        printf(" }\n");
    }

    return 0;
}