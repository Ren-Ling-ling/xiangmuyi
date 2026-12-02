#include "resource.h"
#include<iostream>
using namespace std;
resource::resource(){      // 默认构造
    name="";
    publisher="";
    price=0;
    available=true;        // 默认在馆
}
resource::resource(string name,string publisher,double price){   // 带参构造
    this->name=name;          // this-> 用来区分“成员”和“同名参数”
    this->publisher=publisher;
    this->price=price;
    available=true;
}
bool resource::borrow(){        // 借（默认实现）
    if(!available)return false;    
    available=false;    // 标记不在馆
    return true;
}
void resource::returnItem(){
    available=true;
}
resource::~resource(){}         // 虚析构
string resource::Getname(){return name;}
string resource::Getpublisher(){return publisher;}
double resource::Getprice(){return price;}
bool resource::Getavailable(){return available;}
int resource::getborrowdays(){return 0;}     // 默认0
double resource::calfine(int daysBorrowed){return 0;}    // 默认0
void resource::setborrower(const string& who)
{
    borrower=who;
}
void resource::restorestate(bool avail,const string&who){
    available=avail;
    borrower=who;
}
string resource::Getborrower(){
    return borrower;
}