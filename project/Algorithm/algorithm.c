#include <stdio.h>
#include <time.h>
#include <stdlib.h>

typedef struct {
    int w;
    int v;
    double vPw;

} item;



//파일하나의 정보
int n, C;
item Items[100000];
int vPwDex[100000];
int tmp[100000];//임시배열
//

//그리디용 머지소트
void merge(int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        // 내림차순으로 하려면 > 로 변경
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
//~그리디용 머지소트

//맥스값찾기
int Max2(int a, int b){ 
int M = a;
if(b>M) M = b;
return M;
}
int Max3(int a, int b, int c){ 
int M = a;
if(b>M) M = b;
if(c>M) M = c;
return M;
}
//

//동적계획 알고리즘
void DPal(){
    //동적할당 표 만들기
    //n 가짓수 C 무게
    // 1. 행(n + 1개)을 가리키는 포인터 배열 할당
    int **K = (int **)malloc((size_t)(n + 1) * sizeof(int *));
    if (K == NULL) {
        exit(1);
    }

    // 2. 각 행마다 열(C + 1개) 할당 및 0으로 초기화
    for (int i = 0; i < n+1; ++i) {
        K[i] = (int *)calloc((size_t)(C + 1), sizeof(int));
        if (K[i] == NULL) {
            // 중간 실패 시 이미 할당된 행 해제
            for (int j = 0; j < i; ++j) {
                free(K[j]);
            }
            free(K);
            exit(1);
        }
    }
    for (int i = 0; i < n+1; ++i) {
        K[i][0] = 0;
    }
    //
    for(int w =0; w<C+1;++w){
    K[0][w] =0; // 물건 0이란 어떤 물건도 고려하지 않을 때
    }

    //동적할당 알고리즘
    for(int i =1;i<n+1;++i){
        for(int w =1; w<C+1;++w){ // w는 배낭의 (임시) 용량 
            if ( Items[i-1].w > w ) // 물건 i의 무게가 임시 배낭 용량을 초과하면 
                K[i][w] = K[i-1][w];
            else // 물건 i를 배낭에 담지 않을 경우와 담을 경우 고려 
                K[i][w] = Max2(K[i-1][w], K[i-1][w-Items[i-1].w]+Items[i-1].v);
        }
    }

    printf("물건%d개 자루무게%d일때, 최대 %d의 가치를 들 수 있다.\n",n,C,K[n][C]);

    // 3. 메모리 해제 (할당의 역순: 각 행 -> 행 포인터 배열)
    for (int i = 0; i < n+1; ++i) {
        free(K[i]);
    }
    free(K);
    //표의 완성.

    return;
}
//~동적계획

//분기한정의 한정값 생성
int mayMax(int i, int iv, int iw){//i는 지금 넣을지 말지 고민하는 순번
    for (int j = 0; j < C; ++j) {
        if (vPwDex[j] >= i) {
            if (Items[vPwDex[j]].w < (C - iw)) {
                iv += Items[vPwDex[j]].v;
                iw += Items[vPwDex[j]].w;
            }
    }
    else{
        iv+=Items[vPwDex[j]].vPw * (C-iw);
        break;
        }
    }
    return iv;
}

//분기한정(재귀함수), 결과값은 투데이 베스트
int todayBest = 0;
//BaBal(0,0,0)로 호출

void BaB(int i, int iv, int iw) { //i는 지금 넣을지 말지 고민하는 순번,v,w는 현재 가치, 담을수 있는 무게
    if (i > n && iw <= C) {
        todayBest = max(iv, todayBest);
        return;
    }
    if((iw>C)||(mayMax(i,iv,iw)<=todayBest)){
        return;
    }
    BaB(i++,iv+Items[i].v,iw+Items[i].w);
    BaB(i++,iv,iw);
}

/*
//~분기한정
bool유전자배열pool, 후보갯수genomesN= n/2, 
pool[genomesN][n]
Pfitness[genomesN]

for i in range(0:genomesN):
for j in range(0:n):
pool[i][j]= bool(rand(time())%2)


#적합도 평가
fitfun()
for i in range(0:genomesN):
iw=0
for j in range(0:n):
Pfitness[i]+=pool[i][j]*v[j]
iw+=pool[i][j]*w[j]
if(iw>C):
Pfitness= 0
#무게가 C를 초과하는 후보해의 적합도는 0으로 함. 
break

return




#룰렛 휠 선택
전체량genomesN
sum
#1점 교차, 
#돌연변이 (0/1 변환).
*/



//시간측정함수
static double elapsed_seconds(struct timespec start, struct timespec end) {
    return (double)(end.tv_sec - start.tv_sec) + (double)(end.tv_nsec - start.tv_nsec) / 1e9;
}
//~시간측정함수


int main(void) {

    //파일열기절차
    FILE *fp = fopen("input.txt", "r");
    if (fp == NULL) {
        perror("파일 열기 실패");
        return 1;
    }

        if (fscanf(fp, "%d %d", &n, &C) != 2) {
        fclose(fp);
        return 1;
    }
    
    fscanf(fp, "%d %d", &n, &C);//n+c
    for (int i = 1; i < n+1; ++i) {
        fscanf(fp, "%d %d", &Items[i].w, &Items[i].v);
        Items[i].vPw = (double)Items[i].v / (double)Items[i].w;
        vPwDex[i] = i;
    }

    fclose(fp);
   //~파일열기절차

//그리디 알고리즘(인덱스만 변경)

	merge_sort(1,n) ;
//~그리디

struct timespec t_start, t_end;

    //알고리즘 실행 전 시각 기록
    if (clock_gettime(CLOCK_MONOTONIC, &t_start) != 0) {
        perror("clock_gettime 시작 실패");
        return 1;
    }
    //


    // 2. 측정할 알고리즘 구간 (파일 읽기 시간은 보통 제외하고 순수 알고리즘만 측정) */

    //알고리즘 실행 후 시각기록
    if (clock_gettime(CLOCK_MONOTONIC, &t_end) != 0) {
        perror("clock_gettime 종료 실패");
        return 1;
    }
    //

    
    double sec = elapsed_seconds(t_start, t_end);
    printf("수행시간: %.6f 초 (%.3f ms)\n", sec, sec * 1000.0);
    

    // 확인용 출력
    for (int i = 0; i < n; i++) {
        printf("%d %d\n", Items[i].w, Items[i].v);
    }

    return 0;
}
