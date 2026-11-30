#include <iostream>
#include <fstream>
#include <vector>
using namespace std;


class HourTemp{
    public:
    int hour;
    double temperature;

    HourTemp(int a=0, int b=0) : hour(a), temperature(b) {};
};

int main(){
    vector<HourTemp> days;

    ifstream is{ "temp.txt"};
    if(!is){
        cerr<< "파일 오픈에 실패하였습니다. " <<endl;
        exit(1);
    }

    int hour;
    double temperature;

    while(is >> hour >> temperature){// 띄어쓰기를 구분자로 지어 읽는다.
        days.push_back(HourTemp(hour,temperature));
        cout << hour << "시 : 온도 " <<temperature << endl;
    }

    for(HourTemp t : days){
        cout << t.hour << "시 : 온도 " <<t.temperature << endl;
    }
    return 0;
}

//.close()를 닫아야 잘닫아짐. 파일 스트림 닫기

//넘어가기