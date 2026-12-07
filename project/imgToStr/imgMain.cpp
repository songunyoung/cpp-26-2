/*
1.	이미지를 배열로 바꿔 읽는 기능, 이게 c++에서 어떻게 되는건지 찾아봐야한다. 배열로 바꿀수 있으면 흑백으로 바꾸는 기능은 for문정도로 빠르게 구현할수 있을것이다.
2.	크기 압축기능, 주변 배열 4칸을 1칸으로 바꾸는 등의 기능, 예시는 4칸이나 세로축, 폰트의 이미지 배열에 따라 1 4 9 16이렇게 n제곱수로 바꾸는것도 가능해야한다.
27에 작성하려고 했지만, 휴일이 있느니 23을 금요일부터 작성해서 일요일날 업로드

3.	주변 배열 n^2수를 비교해서 그 부분을 1로 표현할지, 다만 이 1/0변환과정에도 크기가 압축되어야 할지 의문이다.
4.	일단 123번의 기능으로 폰트의 이미지를 1/0으로 바꾸고, 그 이미지들의 리스트를 코드에 내장해야한다. 이 이미지가 코드 변환의 기준이 될것이다. 이 폰트는 (세로너비는 전부 동일하나 가로너비가 각자 다르기에) 가로너비에 대한 정보와 이미지를 담을 2차원 배열이 한세트인 클래스로 저장되어야 할것이다.
5.	그리고 실제로 변환할 이미지를 다운받아서 폰트의 이미지랑 비교하여 가장 맞을 이미지를 출력하는방식이 될것이다. 이때 가로너비를 기준으로 일치도를 계산하는 기능, (공백을 _ / 것을 우선적으로 검색하는 등)의 최적화도 해야할 것이다.

*/
//아스키아트 https://www.jhnsoft.co.kr/asciiart-generator/
//기준은 arial font
// abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()_+-=~`[]{}|;:'",.<>?/\\

/*
ai가 알려주는 기본적인 아스키 아트
세로2x1비트의 밝기를 계산해서 한 글자로 바꾸는 방식
ㅡ추천 문자 집합 (어두움 → 밝음)
기본 10단계 (빠르고 깔끔함): @%#*+=-:. 
세밀한 단계 (계조 표현 강화): $@B%8&WM#*oahkbdpqwmZO0QLCJUYXzcvunxrjft/\|()1{}[]?-_+~<>i!lI;:,"^'. `

3. 구현 순서 (파이프라인)
입력 처리: 이미지 파일 경로를 받고, 가로 출력 너비(예: 80~120자)와 반전 여부를 옵션으로 받습니다.
리사이징: 목표 가로 길이에 맞춰 세로 길이를 계산합니다. 예를 들어 문자 세로/가로 비율 보정 계수를 0.5로 잡으면 new_height = int(orig_height * (new_width / orig_width) * 0.5) 형태로 맞춥니다.
밝기 계산 및 문자 선택: 각 픽셀의 밝기 값을 0.0 ~ 1.0 또는 0 ~ 255로 정규화한 뒤, 문자 배열 길이에 비례하는 인덱스를 골라 문자열로 누적합니다.
출력: 행 단위로 줄바꿈(\n)을 넣어 콘솔에 출력하거나 .txt 파일로 저장합니다.
*/

//텍스트로 변환한 이미지를 텍스트 파일 하나에 저장하는 기능을
//폰트 개체
//이름이자 변환될 문자'', 이미지 자체의 높이(얜 모든 글자가 동일한가?), 너비, 10이미지벡터
class ImgIsStr {
    ImgIsStr() {
        // 생성자에서 필요한 초기화 작업 수행
        char name;
        int width, height;
        vector<vector<bool>>(height, vector<bool>(width));
    }
    ~ImgIsStr() {
        // 소멸자에서 필요한 정리 작업 수행
        
    }

};



#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <iostream>
#include <vector>
using namespace std;

int main() {
    int width, height, channels;//가로 세로, 픽셀당 채널?컴포넌트 갯수?,
    const int goal = 100, image2 = 10; // 예시로 10개의 이미지를 처리할 것임
    int width2, height2;//가로 세로, 이미지 갯수

    // 1. 이미지 파일 로드 (JPEG, PNG, TGA, BMP 등의 이미지 포맷)
    //각 픽셀의 256 컬러 RGB 값들이 저장되는 배열
    // req_desired_channels가 0이면 원본 채널 유지 (RGB는 3, RGBA는 4)
    // 결로중 한국어가 있으면 실패할수 있음...
    unsigned char* imgDa = stbi_load("butterfly_50jpg.jpg", &width, &height, &channels, 0);//""안에 이미지

    cout << "로드됨?" << endl;

    // 2. 벡터 배열화
    //size_t 란게 배열인텍스 표현하기 좋다더라.
    //unsigned char 0 ~ 255 1바이트의 자료형
    size_t total_bytes = static_cast<size_t>(width) * height * channels;
    vector<unsigned char> pixel_array(imgDa, imgDa + total_bytes);

    // 3. imgDa가 할당한 메모리 해제
    stbi_image_free(imgDa);

    // 3차원 벡터,2차원백터(흑백)
    vector<vector<vector<unsigned char>>> img3Da(height, vector<vector<unsigned char>>(width, vector<unsigned char>(channels)));
    vector<vector<unsigned char>> img2Da(height, vector<unsigned char>(width));
    vector<vector<vector<bool>>> img1Da(image2 ,vector<vector<bool>>(height2, vector<bool>(width2)));

    // 3차원 벡터화
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            for (int z = 0; z < channels; ++z) {
                size_t idx = (static_cast<size_t>(y) * width + x) * channels + z;
                img3Da[y][x][z] = imgDa[idx];
            }
        }
    }

    //흑백
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            size_t idx = (static_cast<size_t>(y) * width + x) * channels;
            img2Da[y][x] = (img3Da[y][x][0] + img3Da[y][x][1] + img3Da[y][x][2]) / 3;
        }
    }

    //일정 높이까지 크기 압축 4->1
    while( height < 1000){
        height /= 2;
        width /= 2;
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                size_t idx = (static_cast<size_t>(y) * width + x) * channels;
                img2Da[y][x] = (img2Da[2*y][2*x] + img2Da[2*y][2*x+1] + img2Da[2*y+1][2*x] + img2Da[2*y+1][2*x+1]) / 4;
            }
        }
    }

    //1/0변환? 한칸 주변 4칸과 자기칸을 비교해서 생성, 테두리는 계산x
    for (int y = 1; y < height-1; ++y) {
        for (int x = 1; x < width-1; ++x) {
            if( (pow(img2Da[y][x] - img2Da[y-1][x],2) + pow(img2Da[y][x] -img2Da[y+1][x],2)+ pow(img2Da[y][x] - img2Da[y][x-1],2)+pow(img2Da[y][x] - img2Da[y][x+1],2) ) /4 <=goal ){
                img1Da[0][y][x] = false;
            }
            else{
                img1Da[0][y][x] = false;        

            }
        }
    }
    
    //이미지 출력
    cout << "이미지 출력ㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡ" <<endl;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            size_t idx = (static_cast<size_t>(y) * width + x) * channels;
            cout << (unsigned int)img2Da[y][x] << " ";
        }
        cout << endl;
    }

    return 0;
}