#include <iostream>
#include <fstream>
#include <vector>
using namespace std;


class TempDate {
public:    
    int hour;
    double temperature;
};


int main() {
    ifstream is { "temp.txt"};
    if (!is) {
        cerr << "파일 오픈에 실패하였습니다 " << endl;
        exit(1);
    }

    int hour;
    double temperature;
    vector<TempDate> dateVec;

    while (is >> hour >> temperature) {
        cout << hour << "시: 온도 " << temperature << endl;
        TempDate a;
        a.hour = hour;
        a.temperature = temperature;
        dateVec.push_back(a);
    }


    cout << "클래스 타입 배열 출력" << endl;
    for (int i = 0; i < dateVec.size(); i ++) {
        cout << dateVec[i].hour  << "시: 온도 " << dateVec[i].temperature << endl;
    }

    return 0;
}