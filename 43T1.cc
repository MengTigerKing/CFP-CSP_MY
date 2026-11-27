#include <iostream>
#include <cmath>
#include <vector>
#include <cstdio>

using namespace std;

int n,m,k;

int main(void){
    double t =0;//各个环节相加之后的总耗时
    double u2=0;//表示方差
    double u=0;//表示标准差
    //输入三个正整数
    cin>>n>>m>>k;
    vector<double> mc(n); //n个环节的总平均耗时
    for(int i =0;i<n;i++){
        cin>>mc[i];
        t+=mc[i];
    }
    vector<double> sigma(n); //各个环节的标准差
    for(int i =0;i<n;i++){
        cin>>sigma[i];
        u2+=pow(sigma[i],2);
    }
    u = sqrt(u2);
    double z=(m-t)/u;
    struct Point{
        double x;
        double y;
    };
    int i2 = 0;//存放最接近的那个值的下标
    /*创建k个points和pints的横坐标与z的差的绝对值的mini*/
    vector<Point> points(k);
    double mini;
    for(int i=0;i<k;i++){
        cin >> points[i].x;
        if(i ==0){
            mini = fabs(points[0].x-z);
        }
        //查找最小的然后
        if(mini>fabs(points[i].x-z)){
            mini = fabs(points[i].x-z);
            i2 = i;
        }
    }
    for(int i=0;i<k;i++){
        cin >> points[i].y;
        if(i == i2){
            printf("%.3lf",points[i].y);
        }
    }
}