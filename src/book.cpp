#include"book.h"
#include "book.h"
#include "magazine.h"
#include "eresource.h"
#include<iostream>
using namespace std;
book::book():resource(){     // 默认构造：先调基类默认构造
    isbn="";
    page=0;
}
bool book::isvalidisbn()const{
    if(isbn.length()!=13){
        return false;
    }
    for(int i=0;i<13;i++){
        if(isbn[i]<'0'||isbn[i]>'9'){
            return false;
        }
    }
    int sum=0;
    for(int i=0;i<12;i++){
        int dig=isbn[i]-'0';    // 字符转数字：'7'-'0'=7
        if(i%2==0){
            sum+=dig*1;
        }
        else{
            sum+=dig*3;
        }
    }
    int check=(10-sum%10)%10;   // 理论校验位
    int finally=isbn[12]-'0';   // 实际的第 13 位
    return check==finally;
}
book::book(string name,string isbn,string publisher,double price,int page):resource(name,publisher,price)
{   // 重载构造函数：用参数初始化图书信息

this->isbn=isbn;
this->page=page;
available=true;    // 新书默认在馆
}
void book::show(){    // 打印图书信息（多态）
    cout << "书名:" << name << " 出版社:" << publisher << " ISBN:" << isbn << " 价格:" << price << " 页数:" << page << " 状态:" << (available ? "在馆" : "不在馆");
     if (!borrower.empty()) cout << " 借阅人:" << borrower;
     cout<< endl;
}  // 输出图书信息
int book::Getpage(){return page;}
int book::getborrowdays(){return BORROW_DAYS;}
double book::calfine(int daysBorrowed){
    if(daysBorrowed>BORROW_DAYS)return (daysBorrowed-BORROW_DAYS)*FINE_PER_DAY;
  return 0;
}
void book::writetoFile(ofstream&out){
     out << "图书," << name << "," << publisher << "," << price << ","<< isbn << "," << page << "," << (available ? 1 : 0) << "," << borrower << endl;
}      // 首字段“图书”=类型标识，读取时据此 new book