#ifndef user_h
#define user_h
#include<string>
#include<vector>
#include <ctime>    
#include"resource.h"
using namespace std;

struct borrowRecord{    // 一条借阅记录
    string name;
     time_t borrowtime;
     int borrowDays;
};

class user{          // 用户抽象基类
    string name;
    string department;
    int maxbook;
    int borrowcount;
    vector<borrowRecord>borrowedBooks;    // 借阅单（STL vector）


public:
user();
user(string name,string department,int maxbook);
bool borrowbook(resource&r);   // 借书（引用参数：不复制、保持多态）
bool returnbook(resource&r);    // 还书
virtual void show();
virtual ~user();
string Getname();
string Getdepartment();
virtual string GetuserId()=0;  // 纯虚：学号/工号/编号
virtual string Getrolename()=0;  // 纯虚：学号/工号/编号
int Getmaxbook();
int Getborrowcount();
void simulateborrowdays(const string&rname,int daysago);
void showRecords();
vector<borrowRecord> Getrecord();
void restoreborrow(const vector<borrowRecord>&recs);
};
#endif