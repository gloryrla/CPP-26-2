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
        "Kim", "Lee", "Park", "Kim", "Choi", "Lee"};
    queue<string> q;
    stack<string> st;
    set<string> s;
    map<string, int> m;
    // TODO 1: 각 컨테이너에 데이터 저장
    for (int i = 0; i < students.size(); i++)
    {
        q.push(students[i]);
        st.push(students[i]);
        s.insert(students[i]);
    }

    for (int i = 0; i < students.size(); i++) {
        m[students[i]]++;
    }

    
    // TODO 2: 각 컨테이너의 데이터를 출력
    cout << "[vector] 전체 신청 기록" << endl;
    for (int i = 0; i < students.size(); i++)
    {
        cout  << students[i] << " ";
        
    }
    cout << endl;


    cout << endl;
    cout << "[queue] 신청 순서대로 처리 " << endl;
    for (int i = 0; i < students.size(); i++)
    {
        cout << q.front() << " ";
        q.pop();
        
    }
    cout << endl;


    cout << endl;
    cout << "[stack] 최근 신청부터 처리" << endl;
    for (int i = 0; i < students.size(); i++)
    {
        cout  << st.top() << " ";
        st.pop();
        
    }
    cout << endl;

    cout << endl;
    cout << "[set] 중복을 제외한 학생 명단" << endl;
    for (auto &it : s) {
        cout << it << " ";
    }
    cout << endl;

    //map
    cout << endl;
    cout << "[map] 학생별 신청 횟수" << endl;
    for (auto &it : m)
    {
        cout << it.first << " :: " << it.second << endl;
    }

    return 0;
}