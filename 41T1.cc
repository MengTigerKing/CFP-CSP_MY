#include <iostream>
#include <cstdio>
#include <cmath>
#include <vector>
using namespace std;

int n;
int main(void){
    cin>>n;
    vector<long long> arr(n);
    int count =0;

    for(int i=0;i<n;i++){
        cin>>arr[i];
        int a =arr[i];
        int count0 = 0;
        int count1 = 0;
        while(a!=0){
            if(a%2==0){
                count0++;
            }
            else if(a%2!=0){
                count1++;
            }
            a/=2;
        }
        if(count0==count1){
            count++;
        }
    }
    cout<<count;
}