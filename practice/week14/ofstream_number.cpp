/*클래스야? 인클루드파일이 아닌가? 함수로 써?
cerr 오류메시지, 노버퍼즉시출력
데이터 스트림
*/

#include <iostream>
#include <fstream>
using namespace std;

int main(){
    ofstream os{ "unmbers.txt"};
    if(!os){
        cerr<< "파일 오픈에 실패하였습니다. " <<endl;
        exit(1);
    }
    for (int i =0; i <100;++i){
        os << i << " " ;
    }
    return 0;
}