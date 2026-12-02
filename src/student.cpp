#include "student.h"
#include <iostream>
using namespace std;

student::student():user(){ // 委托基类构造
    id="";
}
student::student(string name, string id,string department, int maxbook) :user(name,department,maxbook){
   
    this->id = id;
}                      // 还书成功：更新图书与学生的状态

void student::show() {
    user::show();
    cout << "学号："<<id<< endl;
}  // 输出学生学号信息
string student::GetuserId() { return id; }   // 多态：登录比对用
string student::Getrolename(){return "学生";} // 多态：权限/存盘用
