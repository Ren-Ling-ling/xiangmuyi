#ifndef resource_h
#define resource_h
#include<string>
#include<fstream>
using namespace std;
class resource{
    protected:
    string name;
    string publisher;
    double price;
    bool available;
    string borrower;
    public:
    resource();
    resource(string name,string publisher,double price);
    virtual void show()=0;          // 纯虚：子类必须实现
    virtual void writetoFile(ofstream&out)=0;    // 纯虚：子类必须实现
    virtual bool borrow();          // 虚函数：有默认实现
    virtual void returnItem();
    virtual ~resource();            // 虚析构
    virtual int getborrowdays();    // 默认0
    virtual double calfine(int daysBorrowed);    // 默认0
   string Getpublisher();
    string Getname();
    double Getprice();
    bool Getavailable();
     void setborrower(const string&who);
     void restorestate(bool avail,const string&who);
    string Getborrower();
};
#endif