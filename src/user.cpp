#include"user.h"
#include<iostream>
using namespace std;
static constexpr int SECONDS_PER_DAY = 86400;
user::user(){
    name="";
    department="";
    maxbook=5;
    borrowcount=0;
}
user::user(string name,string department,int maxbook){
    this->name=name;
    this->department=department;
    this->maxbook=maxbook;
    this->borrowcount=0;
}
bool user::borrowbook(resource&r){
if(borrowcount>=maxbook){
   cout<<"借阅失败：借阅数量达到上限"<<endl;
   return false;
}
if(!r.borrow()){    // 资源层多态借出（书/杂志改状态，电子资源恒真）
        cout<<"借阅失败：该资源已被借出"<<endl;
        return false;
    }
    borrowcount++;
    borrowRecord rec;
    rec.name=r.Getname();   // 记资源名
    rec.borrowtime=time(nullptr);  // 记当前时刻
    rec.borrowDays=r.getborrowdays(); // 记可借天数（多态）
    borrowedBooks.push_back(rec);   // 压入 vector
    r.setborrower(name);   // 资源记住借阅人
    cout << name << "成功借阅《" << r.Getname() << "》" << endl;
    return true;
}
bool user::returnbook(resource&r){
    if(r.Getavailable()){  // 本来就没借出
        cout << "归还失败：该资源并未借出" << endl;
        return false;
    }
    r.returnItem();    // 多态恢复在馆
    borrowcount--;     // ③ 已借数 -1 
    for(int i=0;i<(int)borrowedBooks.size();i++){
        if(borrowedBooks[i].name==r.Getname()){
            time_t now=time(nullptr);//时间清零
            int days=(int)((now-borrowedBooks[i].borrowtime)/86400);
            double fine=r.calfine(days);    // 多态算罚款
            r.setborrower("");
            if(fine>0)
             cout << "逾期！已借 " << days << " 天，罚款 " << fine << " 元" << endl;
             else
              cout << "已借 " << days << " 天，未逾期" << endl;
            borrowedBooks.erase(borrowedBooks.begin()+i); // 删除记录
            break;
        }
    }
     cout << name << "成功归还《" << r.Getname() << "》" << endl;
     return true;
}
void user::show(){
     cout << "姓名:" << name << " 院系:" << department<< " 已借:" << borrowcount << " 最大借阅量:" << maxbook << endl;
}
string user::Getname(){return name;}
string user::Getdepartment(){return department;}
int user::Getmaxbook(){return maxbook;}
int user::Getborrowcount(){return borrowcount;}
//假设已经借阅n天，可增加调用体现该功能（menu）
void user::simulateborrowdays(const string& rname, int daysAgo) {
    for (int i = 0; i < (int)borrowedBooks.size(); i++) {
        if (borrowedBooks[i].name == rname) {
            borrowedBooks[i].borrowtime = time(nullptr) - (time_t)daysAgo * 86400;
            break;
        }
    }
}
user::~user(){ }
void user::showRecords(){
    cout << "【" << name << "】当前借阅 " << borrowedBooks.size() << " 本：" << endl;
for(int i=0;i<(int)borrowedBooks.size();i++){
    borrowRecord&rec=borrowedBooks[i];
    time_t now=time(nullptr);
    int days=(int)((now-rec.borrowtime)/SECONDS_PER_DAY);
 cout << "  《" << borrowedBooks[i].name << "》  借阅时间: "<< ctime(&borrowedBooks[i].borrowtime); 
 if(rec.borrowDays==0){
    cout << "（电子资源，无期限）" << endl;
 }
 else if(days>rec.borrowDays){
    cout << " 【逾期 " << (days - rec.borrowDays) << " 天】" << endl;
 }
else{
cout << "      （已借 " << days << " 天，期限 " << rec.borrowDays << " 天）" << endl;
}
}
}
vector<borrowRecord>user::Getrecord(){
    return borrowedBooks;
}
void user::restoreborrow(const vector<borrowRecord>&recs){
    borrowedBooks=recs;
   borrowcount=(int)recs.size();   // 已借数 = 记录条数
}


