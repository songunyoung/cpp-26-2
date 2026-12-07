#include "user.h"
using namespace std;


//엔터단위, 띄어쓰기단위


// 메인  함수
int main() {
	try{
		ifstream file("map.txt");
		if (!file){
			throw runtime_error("파일을 열 수 없습니다: map.txt");
		}
		vector<vector<int>> map;
		// 0은 빈 공간, 1은 아이템, 2는 적, 3은 포션, 4는 목적지
		string line;

		while (getline(file, line)) {
			vector<int> row;
			for (char c : line) {
				if (c >= '0' && c <= '4') {
					row.push_back(c - '0');
				}
			}
			map.push_back(row);
		}

		// 유저의 위치를 저장할 변수
		Magician maglor(20);
		Warrior curassior(20);

		// 게임 시작 
		while (1) { // 사용자에게 계속 입력받기 위해 무한 루프
			maglor.myTurn(map);
			curassior.myTurn(map);
		}
		
	}
	catch (const exception& e) {
		cerr << "오류: " << e.what() << endl;
		exit(1);
	}
}

// 지도와 사용자 위치 출력하는 함수
void displayMap(int map[][mapX], int user_x, int user_y) {
	for (int i = 0; i < mapY; i++) {
		for (int j = 0; j < mapX; j++) {
			if (i == user_y && j == user_x) {
				cout << " USER |"; // 양 옆 1칸 공백
			}
			else {
				int posState = map[i][j];
				switch (posState) {
				case 0:
					cout << "      |"; // 6칸 공백
					break;
				case 1:
					cout << "아이템|";
					break;
				case 2:
					cout << "  적  |"; // 양 옆 2칸 공백
					break;
				case 3:
					cout << " 포션 |"; // 양 옆 1칸 공백
					break;
				case 4:
					cout << "목적지|";
					break;
				}
			}
		}
		cout << endl;
		cout << " -------------------------------- " << endl;
	}
}
