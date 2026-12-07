//람다 간단한 함수 선언 []
#include <iostream>
using namespace std;

#include <iostream>
using namespace std;
int main()
{
    // TODO 1: 평균을 계산하는 람다식 작성
    auto Average = [](int x, int y) { return (x+y)/2; };
    // TODO 2: 합격 여부를 판별하는 람다식 작성
    auto Pass = [](int x){return x>=75;};

    int mid, final;
    cout << "중간고사와 기말고사 점수 입력: ";
    cin >> mid >> final;
    // TODO 3: 람다식을 호출하여 평균 계산
    int c = Average(mid,final);
    // TODO 4: 람다식을 호출하여 합격 여부 출력
    if(Pass(c)){
        cout << "합격하였습니다." <<endl;
    }
    else{
        cout << "불합격 했습니다." <<endl;
    }
    return 0;
}