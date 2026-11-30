//예외상황시 대체실행경로 사용
//try{} throw catch(){} // 함수를 넘어서 전달 
//if랑 다른건 중앙제어식으로 오류를 제어가능
//std::exception    const out_of_range& e 예외
// 잘못된 입력 = invalid_argumant
//exception이란 자료형(str)


#include <iostream>
#include <exception>
using namespace std;

int main(){
    int pizza_slices=0;
    int persons =-1;
    int slices_per_person =0;


    try{
        cout << "피자 조각 수를 입력하시오 : ";
        cin >> pizza_slices;
        if (pizza_slices == 0)
            throw invalid_argument("0은 나눌수 없습니다");

        cout << "사람 수를 입력하시오 : ";
        cin >> persons;
        if (persons ==0)
            throw invalid_argument("0으로 나눌 수 없습니다");
        
        slices_per_person = pizza_slices / persons;
        cout << "한사람 당 피자는" << slices_per_person << "입니다." <<endl;
        
    }
    catch(exception& e){
        cout << "에러 " << e.what() << endl;
    }
    return 0;
}