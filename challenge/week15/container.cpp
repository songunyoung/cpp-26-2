
/*
반복자, 일반화된 포인터 ++ -- ==
c++퀴즈도 한번씩 해야하는데..
outo키워드, 타입을 자동으로 받아줌
컨테이너
링크드 리스트
시작에서 끝까지 반복해서 연산
*/
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <set>
#include <map>
using namespace std;
int main()
{
    vector<string> students = {
    "Kim", "Lee", "Park", "Kim", "Choi", "Lee"
    };
    queue<string> q;
    stack<string> st;
    set<string> s;
    map<string, int> m;
    // TODO 1: 각 컨테이너에 데이터 저장
    for(vector<string>::iterator i = students.begin();i != students.end();++i){
        q.push( *i );
    }
    for(auto i = students.begin();i != students.end();++i){
        st.push( *i );
    }

    int num =0 ;
    for(auto& i : students){
        st.push( i );
        s.insert( i );
        m.insert( make_pair(i,num++) );
    }

    // TODO 2: 각 컨테이너의 데이터를 출력
    while (!q.empty()) {
    cout << q.front() << endl;
    q.pop();
    }
    while (!st.empty()) {
    cout << st.top() << endl;
    st.pop();
    }
    
    for (string i : s){
        cout << i << " ";    
    }
    s.clear();

    for (auto i = m.begin(); i != m.end(); i++){
        cout << i->first << " : " << i->second << endl;
    }


    return 0;
}