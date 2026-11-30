#include <iostream>
#include <cmath>
#include <cstdio>
#include <vector>
using namespace std;

int n;
int a;

struct Points{
    double x;
    double y;
};

int main(){
    cin>>n>>a; //两个正整数
    vector<Points> point(n);
    double count = 0;
    for(int i=0;i<n;i++){
        cin >> point[i].x>>point[i].y;
        double px = point[i].x;
        double py = point[i].y;
        double distance = px*px+py*py;
        if(distance <= (a*a)){
            count ++;
        }
    }
    double pie = 4*(count/n);
    cout<<pie;
}
