#include <iostream>
#include <cmath>
#include <cstdio>
#include <vector>
using namespace std;

//第一行输入两个正整数，一个实数
int n,m;
double q;
//第二行输入n个正整数

int main(void){
    //第一行输入两个正整数，一个实数
    cin>>n>>m>>q;
    //第二行输入
    struct Point{
        int x;
        double y;
    };
    vector<Point> points(n);
    vector<int> weights(n);
    vector<int> values(n);
    for(int i=0;i<n;i++){
        cin>>points[i].x;
        values[i]=points[i].x;//物品价值
    }
    for(int i=0;i<n;i++){
        cin>>points[i].y;
        weights[i]=round(pow(points[i].y,2)*100);//物品重量
    }
    int V =pow(m/q,2)*100;//背包容量
    vector<int> dp(V+1,0);
    for(int i=0;i<n;i++){
        if(weights[i]>V){
            continue;
        }
        for(int j=V;j>=weights[i];j--){
            dp[j] = max(dp[j],dp[j-weights[i]]+values[i]);
        }
    }
    cout<<dp[V];
}