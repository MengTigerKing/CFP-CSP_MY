#include <iostream>
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

int n;//任务数量
int m;//咖啡数量

struct Task{
    int a; //此任务最多可以喝多少杯
    int b; //喝完a杯可以减少多少时间
    double rate; //每杯咖啡减少多少时间(灵活性专属)
};

int main(void){
    cin>>n>>m;
    vector<Task> taskL;
    vector<Task> taskP;
    for(int i=0;i<n;i++){
        int o,t,a,b;
        cin>>o>>t>>a>>b;//t任务时间,a最多可以喝多少杯咖啡,b喝完ai杯咖啡缩短的时间
        if(o==0){
            taskL.push_back({a,b,double(b/a)});
        }
        else if(o==1){
            taskP.push_back({a,b,0});
        } 
    }
    //灵活型的性价比进行逐一排序
    sort(taskL.begin(),taskL.end(),
        [](const Task& a,const Task& b){
            return a.rate>b.rate;
        });
    
}