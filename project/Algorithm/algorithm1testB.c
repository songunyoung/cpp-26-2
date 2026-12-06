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

// 파일 하나의 정보
int n, C;
item Items[100000];
int vPwDex[100000];
int tmp[100000]; // 임시배열

// 그리디용 머지소트
void merge(int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (Items[vPwDex[i]].vPw <= Items[vPwDex[j]].vPw) {
            tmp[k++] = vPwDex[i++];
        } else {
            tmp[k++] = vPwDex[j++];
        }
    }

    while (i <= mid) {
        tmp[k++] = vPwDex[i++];
    }
    while (j <= right) {
        tmp[k++] = vPwDex[j++];
    }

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

// 맥스값 찾기
int Max2(int a, int b) {
    int M = a;
    if (b > M) M = b;
    return M;
}

int Max3(int a, int b, int c) {
    int M = a;
    if (b > M) M = b;
    if (c > M) M = c;
    return M;
}

// 동적계획 알고리즘
int DPal(void) {
    int **K = (int **)malloc((size_t)(n + 1) * sizeof(int *));
    if (K == NULL) {
        exit(1);
    }

    for (int i = 0; i < n + 1; ++i) {
        K[i] = (int *)calloc((size_t)(C + 1), sizeof(int));
        if (K[i] == NULL) {
            for (int j = 0; j < i; ++j) {
                free(K[j]);
            }
            free(K);
            exit(1);
        }
    }

    for (int i = 0; i < n + 1; ++i) {
        K[i][0] = 0;
    }
    for (int w = 0; w < C + 1; ++w) {
        K[0][w] = 0;
    }

    for (int i = 1; i < n + 1; ++i) {
        for (int w = 1; w < C + 1; ++w) {
            if (Items[i - 1].w > w) {
                K[i][w] = K[i - 1][w];
            } else {
                K[i][w] = Max2(K[i - 1][w], K[i - 1][w - Items[i - 1].w] + Items[i - 1].v);
            }
        }
    }

    int ans = K[n][C];
    for (int i = 0; i < n + 1; ++i) {
        free(K[i]);
    }
    free(K);

    return ans;
}

// 분기한정의 한정값 생성 ㅡ 그리디 
int todayBest = 0;
int mayMax(int i, int iv, int iw) {
    if (iw > C) return 0;
    double bound = (double)iv;
    int rem = C - iw;

    for (int j = 0; j < n && rem > 0; ++j) {
        int idx = vPwDex[j];
        if (idx < i) continue; // 이미 결정한 순번(0 ~ i-1)은 건너뜀

        if (Items[idx].w <= rem) {
            rem -= Items[idx].w;
            bound += (double)Items[idx].v;
        } else {
            bound += Items[idx].vPw * (double)rem;
            rem = 0;
            break;
        }
    }
    return (int)bound;
}

void BaB(int i, int iv, int iw) {
    if (iw > C) return;

    if (i == n) {
        todayBest = Max2(iv, todayBest);
        return;
    }

    if (mayMax(i, iv, iw) <= todayBest) {
        return;
    }

    // i번째 물건을 넣는 경우
    BaB(i + 1, iv + Items[i].v, iw + Items[i].w);
    // i번째 물건을 넣지 않는 경우
    BaB(i + 1, iv, iw);
}

//그리디 
int GRal() {
    int value =0;
    int capacity = C;
    for (int j = 0; j < n; ++j) {
        if (capacity >= Items[vPwDex[j]].w) {
            value += Items[vPwDex[j]].v;
            capacity -= Items[vPwDex[j]].w;
        }
        else{
            break;
        }
    }
    return value;
}



bool rand_bool(void) {
    return rand() % 2 == 1;
}

void cross(bool *A, bool *B, int start) {
    bool c;
    for (int i = start; i < n; ++i) {
        c = A[i];
        A[i] = B[i];
        B[i] = c;
    }
}


int longtime=0;//세대 횟수
int GNal(void) {
    int ans = 0;
    int anstime =0;

    int genomN = n / 2;
    if (genomN < 2) genomN = 2;
    if (genomN % 2 == 1) genomN++;
    srand((unsigned int)time(NULL));

    bool **pool = (bool **)malloc((size_t)(genomN) * sizeof(bool *));
    bool **pool2 = (bool **)malloc((size_t)(genomN) * sizeof(bool *));
    int *weights = (int *)calloc((size_t)(genomN), sizeof(int));
    long long *fits = (long long *)calloc((size_t)(genomN), sizeof(long long));

    if (pool == NULL || pool2 == NULL || weights == NULL || fits == NULL) {
        exit(1);
    }

    for (int i = 0; i < genomN; ++i) {
        pool[i] = (bool *)malloc((size_t)(n) * sizeof(bool));
        pool2[i] = (bool *)malloc((size_t)(n) * sizeof(bool));
        if (pool[i] == NULL || pool2[i] == NULL) {
            for (int j = 0; j < i; ++j) {
                free(pool[j]);
                free(pool2[j]);
            }
            free(pool);
            free(pool2);
            free(weights);
            free(fits);
            exit(1);
        }
    }

    for (int i = 0; i < genomN; ++i) {
        for (int j = 0; j < n; ++j) {
            pool[i][j] = rand_bool();
        }
    }

    long long fitsum = 0;
    for (longtime = 0;; ++longtime) {// 수명 20고정

        fitsum = 0;
        for (int i = 0; i < genomN; ++i) {
            fits[i] = 0;
            weights[i] = 0;
            for (int j = 0; j < n; ++j) {
                if (pool[i][j]) {
                    fits[i] += Items[j].v;
                    weights[i] += Items[j].w;
                    if (weights[i] > C) {
                        fits[i] = 0;
                        break;
                    }
                }
            }
        }

        for (int i = 0; i < genomN; ++i) {
            fitsum += fits[i];
        }

        if (fitsum > 0) {
            for (int i = 0; i < genomN; ++i) {
                int luck = rand() % fitsum;
                int j = 0;
                for (; j < genomN; ++j) {
                    luck -= fits[j];
                    if (luck <= 0) break;
                }
                if (j >= genomN) j = genomN - 1;

                for (int k = 0; k < n; ++k) {
                    pool2[i][k] = pool[j][k];
                }
            }
        }

        for (int i = 0; i + 1 < genomN; i += 2) {
            int start = (n > 0) ? (rand() % n) : 0;
            for (int j = 0; j < start; ++j) {
                pool[i][j] = pool2[i][j];
                pool[i + 1][j] = pool2[i + 1][j];
            }
            for (int j = start; j < n; ++j) {
                pool[i][j] = pool2[i + 1][j];
                pool[i + 1][j] = pool2[i][j];
            }
        }

        for (int i = 0; i < genomN; ++i) {
            if (n > 0) {
                int luck = rand() % n;
                pool[i][luck] = !pool[i][luck];
            }
        }

        if (fitsum / genomN - ans < 10) {
            anstime++;
            ans = fitsum / genomN;
        }
        else {
            anstime = 0;
            ans = fitsum / genomN;
        }
        if(anstime>1){
            break;
        }
    }

    for (int i = 0; i < genomN; ++i) {
        free(pool[i]);
        free(pool2[i]);
    }
    free(pool);
    free(pool2);
    free(fits);
    free(weights);

    return ans;
}

// 시간측정함수
double elapsed_seconds(struct timespec start, struct timespec end) {
    return (double)(end.tv_sec - start.tv_sec) + (double)(end.tv_nsec - start.tv_nsec) / 1e9;
}

int main(void) {
    struct timespec t_start, t_end;
    double times[4][4];//방법/파일
    int answer[4];//방법
    const int choice =3;//실행할 파일

    char fileName[4][50] = {"knap_n100.txt", "knap_n1000.txt", "knap_n10000.txt", "knap_n100000.txt"};
    char alName[4][50] = {"그리디","동적계획", "분기한정", "유전알고리즘"};

        const char *File = fileName[choice];
        FILE *fp = fopen(File, "r");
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

        printf("\n\n %s의 경우 \n", fileName[choice]);

        for (int ways = 0; ways < 4; ++ways) {
            // 알고리즘 실행 전 시각 기록
            if (clock_gettime(CLOCK_MONOTONIC, &t_start) != 0) {
                perror("clock_gettime 시작 실패");
                return 1;
            }

            // 2. 측정할 알고리즘
            switch (ways) {
                case 0:
                    answer[0] =GRal();
                     printf("그리디 - 벨류: %d\n", answer[0]);
                    break;
                case 1:
                    answer[1] = DPal();
                    printf("동적계획 - 벨류: %d\n", answer[1]);
                    break;
                case 2:
                    BaB(0, 0, 0);
                    answer[2] = todayBest;
                    printf("분기한정 - 벨류: %d\n", answer[2]);
                    break;
                case 3:
                    answer[3] =GNal();
                    printf("유전 알고리즘 - 평균 적합도: %d\n", answer[3]);
                    break;

            }

            // 알고리즘 실행 후 시각 기록
            if (clock_gettime(CLOCK_MONOTONIC, &t_end) != 0) {
                perror("clock_gettime 종료 실패");
                return 1;
            }

            double sec = elapsed_seconds(t_start, t_end);
            printf("수행시간: %.6f 초 (%.3f ms)\n", sec, sec * 1000.0);
            times[ways][choice] = sec;
        }

    
    printf("{");
    for (int j = 0; j < 4; j++) {
        printf(" %f ,", times[j][choice]);
    }
    printf("}\n");
    return 0;
}