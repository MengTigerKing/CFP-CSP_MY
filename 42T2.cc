#include <iostream>
#include <cmath>

using namespace std;

long long m;//够吃m天
long long n;//投放的苹果
int k;//变质的概率

bool check(long long x){
    long long t = n;
    long long cnt =0;
    while(t>0&&cnt<m){
        long long p = ceil((double)(t*k)/100);
        t -=p;
        if(t<=0){
            break;
        }
        t-=x;
        if(t<0){
            break;
        }
        cnt++;
    }
    if(cnt>=m){
        return true;
    }
    return false;
}

int main(void){
    cin>>n>>k>>m;
    long long left = 1;
    long long right = n;
    long long ans = 0;
    while(left<=right){
        long long mid = (right+left)/2;
        if(check(mid)){
            ans = mid;
            left = mid + 1;
        }
        else{
            right = mid -1;
        }
    }
    cout<<ans;
    return 0;
}
