#include <iostream>
#include <fstream>
using namespace std;

int main(){
    ifstream is{ "unmbers.txt"};
    if(!is){
        cerr<< "파일 오픈에 실패하였습니다. " <<endl;
        exit(1);
    }

    int number;
    while(is >> number){// 띄어쓰기를 구분자로 지어 읽는다.
        cout << number << " ";
    }
    
    cout <<endl;
    cout <<number;
    return 0;
}

//.close()를 닫아야 잘닫아짐. 파일 스트림 닫기

//넘어가기