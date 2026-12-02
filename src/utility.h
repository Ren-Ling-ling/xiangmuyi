#ifndef utility_h
#define utility_h
#include<vector>
using namespace std;

template <typename T>// T 可以是 resource 或 user
void printAll(const vector<T*>& v){
    for(auto it=v.begin();it!=v.end();++it){
       (*it)->show();// 调用各自子类的 show（多态）
    }
}
#endif
//vector<resource*> 与 vector<user*> 复用同一套遍历打印代码，T 自动推导，多态 show 各自生效。