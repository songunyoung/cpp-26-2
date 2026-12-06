#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_ITEMS 100000
#define GA_POP_SIZE 50
#define GA_MAX_GEN 100
#define GA_RUNS 3
#define BAB_MAX_NODES 50000000LL

typedef struct {
    int w;
    int v;
    double vPw;
} item;

int n, C;
item Items[MAX_ITEMS];
int vPwDex[MAX_ITEMS];
int tmp[MAX_ITEMS];

// 가성비(vPw) 기준 내림차순 머지소트
void merge(int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (Items[vPwDex[i]].vPw >= Items[vPwDex[j]].vPw) {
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

// 2. 동적계획 알고리즘 (1차원 DP)
int DPal(void) {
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
    int level;
    int iv;
    int iw;
} BaBNode;

long long bab_nodes = 0;
bool bab_truncated = false;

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
    int bestValue = initialBest;
    bab_nodes = 0;
    bab_truncated = false;

    int stackCap = n + 5;
    BaBNode *stack = (BaBNode *)malloc((size_t)stackCap * sizeof(BaBNode));
    if (!stack) exit(1);

    int top = 0;
    stack[top++] = (BaBNode){0, 0, 0};
    bab_nodes++;

    while (top > 0) {
        if (bab_nodes >= BAB_MAX_NODES) {
            bab_truncated = true;
            break;
        }

        BaBNode curr = stack[--top];

        if (curr.level == n) {
            if (curr.iv > bestValue) bestValue = curr.iv;
            continue;
        }

        if (calcBound(curr.level, curr.iv, curr.iw) <= (double)bestValue) {
            continue;
        }

        int idx = vPwDex[curr.level];
        int nextLevel = curr.level + 1;

        if (calcBound(nextLevel, curr.iv, curr.iw) > (double)bestValue) {
            stack[top++] = (BaBNode){nextLevel, curr.iv, curr.iw};
            bab_nodes++;
        }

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

// 4-1. 기본 GA (세대별 누적 최고 적합도 기록)
int GNal_Basic_Trace(int *genBestHist) {
    int genomN = GA_POP_SIZE;
    int bestOverall = 0;

    bool **pool = (bool **)malloc((size_t)genomN * sizeof(bool *));
    bool **pool2 = (bool **)malloc((size_t)genomN * sizeof(bool *));
    long long *fits = (long long *)calloc((size_t)genomN, sizeof(long long));

    for (int i = 0; i < genomN; ++i) {
        pool[i] = (bool *)calloc((size_t)n, sizeof(bool));
        pool2[i] = (bool *)calloc((size_t)n, sizeof(bool));
    }

    for (int i = 0; i < genomN; ++i) {
        int curW = 0;
        for (int j = 0; j < n; ++j) {
            if ((rand() % 2 == 1) && (curW + Items[j].w <= C)) {
                pool[i][j] = true;
                curW += Items[j].w;
            }
        }
    }

    for (int gen = 0; gen < GA_MAX_GEN; ++gen) {
        long long fitsum = 0;
        for (int i = 0; i < genomN; ++i) {
            long long vSum = 0, wSum = 0;
            for (int j = 0; j < n; ++j) {
                if (pool[i][j]) {
                    vSum += Items[j].v;
                    wSum += Items[j].w;
                    if (wSum > C) {
                        vSum = 0;
                        break;
                    }
                }
            }
            fits[i] = vSum;
            fitsum += vSum;
            if (vSum > bestOverall) bestOverall = (int)vSum;
        }

        // 해당 세대까지의 누적 최고 적합도 저장
        genBestHist[gen] = bestOverall;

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

        for (int i = 0; i + 1 < genomN; i += 2) {
            int point = (n > 0) ? (rand() % n) : 0;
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

        for (int i = 0; i < genomN; ++i) {
            if (n > 0) {
                int mutIdx = rand() % n;
                pool[i][mutIdx] = !pool[i][mutIdx];
            }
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

// 그리디 수리(Repair)
int repairGreedy(bool *chrom) {
    int totalW = 0, totalV = 0;
    for (int j = 0; j < n; ++j) {
        if (chrom[j]) {
            totalW += Items[j].w;
            totalV += Items[j].v;
        }
    }

    for (int j = n - 1; j >= 0 && totalW > C; --j) {
        int idx = vPwDex[j];
        if (chrom[idx]) {
            chrom[idx] = false;
            totalW -= Items[idx].w;
            totalV -= Items[idx].v;
        }
    }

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

// 4-2. GA + 그리디 하이브리드 (세대별 누적 최고 적합도 기록)
int GNal_Greedy_Trace(int *genBestHist) {
    int genomN = GA_POP_SIZE;
    int bestOverall = 0;

    bool **pool = (bool **)malloc((size_t)genomN * sizeof(bool *));
    bool **pool2 = (bool **)malloc((size_t)genomN * sizeof(bool *));
    long long *fits = (long long *)calloc((size_t)genomN, sizeof(long long));

    for (int i = 0; i < genomN; ++i) {
        pool[i] = (bool *)calloc((size_t)n, sizeof(bool));
        pool2[i] = (bool *)calloc((size_t)n, sizeof(bool));
    }

    for (int j = 0; j < n; ++j) pool[0][j] = false;
    repairGreedy(pool[0]);

    for (int i = 1; i < genomN; ++i) {
        for (int j = 0; j < n; ++j) {
            pool[i][j] = (rand() % 2 == 1);
        }
        repairGreedy(pool[i]);
    }

    for (int gen = 0; gen < GA_MAX_GEN; ++gen) {
        long long fitsum = 0;
        int bestIdx = 0;

        for (int i = 0; i < genomN; ++i) {
            int val = repairGreedy(pool[i]);
            fits[i] = val;
            fitsum += val;
            if (val > bestOverall) {
                bestOverall = val;
            }
            if (fits[i] > fits[bestIdx]) {
                bestIdx = i;
            }
        }

        // 해당 세대까지의 누적 최고 적합도 저장
        genBestHist[gen] = bestOverall;

        for (int k = 0; k < n; ++k) pool2[0][k] = pool[bestIdx][k];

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

        for (int k = 0; k < n; ++k) pool[0][k] = pool2[0][k];
        for (int i = 1; i + 1 < genomN; i += 2) {
            int point = (n > 0) ? (rand() % n) : 0;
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

        for (int i = 1; i < genomN; ++i) {
            if (n > 0) {
                int mutIdx = rand() % n;
                pool[i][mutIdx] = !pool[i][mutIdx];
            }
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

    char fileName[4][50] = {"knap_n100.txt", "knap_n1000.txt", "knap_n10000.txt", "knap_n100000.txt"};

    FILE *fp_g1 = fopen("graph1_runtime.csv", "w");
    FILE *fp_g2 = fopen("graph2_ga_fitness.csv", "w");
    if (!fp_g1 || !fp_g2) {
        perror("CSV 파일 생성 실패");
        return 1;
    }

    // CSV 헤더 작성
    fprintf(fp_g1, "n,DP_time,BaB_time,GA_basic_time,GA_greedy_time\n");
    fprintf(fp_g2, "n,gen,GA_basic_best_avg,GA_greedy_best_avg\n");

    for (int idx = 0; idx < 4; ++idx) {
        FILE *fp = fopen(fileName[idx], "r");
        if (fp == NULL) {
            perror("입력 파일 열기 실패");
            fclose(fp_g1);
            fclose(fp_g2);
            return 1;
        }

        if (fscanf(fp, "%d %d", &n, &C) != 2) {
            fclose(fp);
            fclose(fp_g1);
            fclose(fp_g2);
            return 1;
        }

        for (int j = 0; j < n; ++j) {
            if (fscanf(fp, "%d %d", &Items[j].w, &Items[j].v) != 2) {
                fclose(fp);
                fclose(fp_g1);
                fclose(fp_g2);
                return 1;
            }
            Items[j].vPw = (Items[j].w != 0) ? ((double)Items[j].v / (double)Items[j].w) : 0.0;
            vPwDex[j] = j;
        }
        fclose(fp);

        merge_sort(0, n - 1);

        int greedyVal = GRal();

        clock_gettime(CLOCK_MONOTONIC, &t_start);
        int optVal = DPal();
        clock_gettime(CLOCK_MONOTONIC, &t_end);
        double dpTime = elapsed_seconds(t_start, t_end);

        clock_gettime(CLOCK_MONOTONIC, &t_start);
        int babVal = BaB_Iterative(greedyVal);
        clock_gettime(CLOCK_MONOTONIC, &t_end);
        double babTime = elapsed_seconds(t_start, t_end);

        long long basicHistSum[GA_MAX_GEN] = {0};
        long long greedyHistSum[GA_MAX_GEN] = {0};
        int histBuf[GA_MAX_GEN];

        long long gaBasicFinalSum = 0;
        double gaBasicTimeSum = 0.0;
        for (int r = 0; r < GA_RUNS; ++r) {
            clock_gettime(CLOCK_MONOTONIC, &t_start);
            gaBasicFinalSum += GNal_Basic_Trace(histBuf);
            clock_gettime(CLOCK_MONOTONIC, &t_end);
            gaBasicTimeSum += elapsed_seconds(t_start, t_end);

            for (int g = 0; g < GA_MAX_GEN; ++g) {
                basicHistSum[g] += histBuf[g];
            }
        }

        long long gaGreedyFinalSum = 0;
        double gaGreedyTimeSum = 0.0;
        for (int r = 0; r < GA_RUNS; ++r) {
            clock_gettime(CLOCK_MONOTONIC, &t_start);
            gaGreedyFinalSum += GNal_Greedy_Trace(histBuf);
            clock_gettime(CLOCK_MONOTONIC, &t_end);
            gaGreedyTimeSum += elapsed_seconds(t_start, t_end);

            for (int g = 0; g < GA_MAX_GEN; ++g) {
                greedyHistSum[g] += histBuf[g];
            }
        }

        double gaBasicTimeAvg = gaBasicTimeSum / GA_RUNS;
        double gaGreedyTimeAvg = gaGreedyTimeSum / GA_RUNS;

        double avgGaBasicFinal = (double)gaBasicFinalSum / GA_RUNS;
        double avgGaGreedyFinal = (double)gaGreedyFinalSum / GA_RUNS;

        double errBasic = (optVal > 0) ? ((optVal - avgGaBasicFinal) / (double)optVal) * 100.0 : 0.0;
        double errGreedy = (optVal > 0) ? ((optVal - avgGaGreedyFinal) / (double)optVal) * 100.0 : 0.0;

        printf("\n==================================================\n");
        printf("파일: %s | n = %d | C = %d\n", fileName[idx], n, C);
        printf("그리디 값: %d | 최적값(DP): %d | DP 시간: %.6f초\n", greedyVal, optVal, dpTime);
        printf("분기한정 값: %d | 노드 수: %lld%s | 시간: %.6f초\n",
               babVal, bab_nodes, bab_truncated ? "(상한도달)" : "", babTime);
        printf("GA(기본) 평균최고: %.2f | 오차율: %.2f%% | 평균시간: %.6f초\n",
               avgGaBasicFinal, errBasic, gaBasicTimeAvg);
        printf("GA+그리디 평균최고: %.2f | 오차율: %.2f%% | 평균시간: %.6f초\n",
               avgGaGreedyFinal, errGreedy, gaGreedyTimeAvg);

        // 그래프 1 데이터 기록
        fprintf(fp_g1, "%d,%.6f,%.6f,%.6f,%.6f\n",
                n, dpTime, babTime, gaBasicTimeAvg, gaGreedyTimeAvg);

        // 그래프 2 데이터 기록 (세대별 3회 평균)
        for (int g = 0; g < GA_MAX_GEN; ++g) {
            double bAvg = (double)basicHistSum[g] / GA_RUNS;
            double grAvg = (double)greedyHistSum[g] / GA_RUNS;
            fprintf(fp_g2, "%d,%d,%.2f,%.2f\n", n, g + 1, bAvg, grAvg);
        }
    }

    fclose(fp_g1);
    fclose(fp_g2);
    printf("\nCSV 저장 완료: graph1_runtime.csv, graph2_ga_fitness.csv\n");
    return 0;
}