#include"eresource.h"
#include<iostream>
using namespace std;
eresource::eresource():resource(){
    url="";
    format="";
}
eresource::eresource(string name,string publisher,double price,string url,string format):resource(name,publisher,price)
{
    this->url=url;
    this->format=format;
}
void eresource::show(){
   cout << "电子资源名称:" << name << " 出版社:" << publisher << " 价格:" << price  << " 网址:" << url << " 格式：" << format ;
   if (!borrower.empty()) cout << " 借阅人:" << borrower;
   cout<< endl;

}
bool eresource::borrow(){       // 覆盖：电子资源不限借
    return true;
}
void eresource::returnItem(){   // 覆盖：空实现（无需归还）
    
}
void eresource::writetoFile(ofstream&out){
    out << "电子资源," << name << "," << publisher << "," << price << "," << url << "," << format << "," << (available ? 1 : 0) << "," << borrower << endl;
}