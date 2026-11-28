#include <iostream>
#include <iomanip>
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
    vector<Task> taskL;//灵活型任务
    vector<Task> taskP;//普通型任务
    double total_t = 0;//总时间
    for(int i=0;i<n;i++){
        int o,t,a,b;
        cin>>o>>t>>a>>b;//t任务时间,a最多可以喝多少杯咖啡,b喝完ai杯咖啡缩短的时间
        total_t += t;
        if(o==0){
            double rate = (a > 0) ? double(b) / a : 0.0;  
            taskL.push_back({a,b,rate});
        }
        else if(o==1){
            taskP.push_back({a,b,0});
        } 
    }
    //灵活型的性价比进行逐一排序,按性价比从大到小排序(贪心)
    sort(taskL.begin(),taskL.end(),
        [](const Task& a,const Task& b){
            return a.rate>b.rate;
        });

    //背包容量:分配的咖啡数
    //物品数量:普通型的任务数量
    //价值:缩短的时间
    //物品重量:缩短时间需要消耗的咖啡数量
    int N=taskP.size();
    int V = m;
    vector<int> weights(N);
    vector<int> value(N); 
    vector<int> dp(V+1,0);
    dp[0] = 0;
    for(int i=0;i<N;i++){
        weights[i] = taskP[i].a;
        value[i] = taskP[i].b;
    }
    for(int i = 0;i<N;i++){
        if(weights[i]>V){
            continue;
        }
        for(int j=V;j>=weights[i];j--){
            dp[j] = max(dp[j],dp[j-weights[i]]+value[i]);
        }
    }

    double min_time = total_t;//记录最短时间

    //枚举分配给普通型任务
    for(int j =0;j<=m;j++){
        //说明j杯无法恰好给普通型分配出去
        if(dp[j] == -1e9){
            continue;
        }
        int rem_coffee = m-j;//剩余可以分配的咖啡数量
        double current_reduce = dp[j]; //当前减少的时间
        //根据不同的普通型的数量进行灵活型的遍历
        for(int i=0;i<taskL.size();i++){//注意这里已经按性价比从大到小排放好了
            if(rem_coffee==0){
                break;
            }
            int use = min(rem_coffee,taskL[i].a);//比较剩余咖啡数量和灵活型的最大咖啡数量
            current_reduce += use*taskL[i].rate;//缩短相应比例的时间
            rem_coffee -= use;
        }
        min_time =min(min_time,total_t - current_reduce);      
    }
    cout << fixed << setprecision(6) << min_time;
}