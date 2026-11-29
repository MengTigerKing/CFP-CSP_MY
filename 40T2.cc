#include <iostream>
#include <cstdio>
#include <cmath>
#include <vector>

using namespace std;

int fsuan(int x,int k){
    int a = (x*x+k*k)%8;
    int ret = a^k;
    return ret;
}

int gsuan(int x,int k){
    vector<int> arr(9);
    int n = 8;
    while(x > 0){
        arr[n] = x%2;
        n--;
        x/=2;
    }
    for(int i=0;i<n+1;i++){
        arr[i] = 0;
    }
    int c = arr[6]*4+arr[7]*2+arr[8]*1;
    int b = arr[3]*4+arr[4]*2+arr[5]*1;
    int a = arr[0]*4+arr[1]*2+arr[2]*1;
    int d = c^fsuan(b,k);
    int e = a^fsuan(c,k);
    int ret = b*64+d*8+e;
    return ret;
}

int n,m;
int main(void){
    cin>>n>>m;
    vector<int> krr(m);
    vector<int> arr(n);
    for(int i=0;i<m;i++){
        cin >> krr[i];
    }
    for(int i=0;i<n;i++){
        cin >> arr[i];
    }
    
    //ans[最终结果] = 初始输入 
    vector<int> ans(512); 
    //正向打标:枚举所有512种可能的初始值
    for(int x =0;x<512;x++){
        int cur = x ;
        //这里m是k的下标，因为整体变换是根据m这个序列来的
        for (int i = 0;i<m;i++){
            cur = gsuan(cur,krr[i]);
        }
        //计算出的结果cur对应的输入就是x
        ans[cur] = x;
    }

    //回答n次询问arr[i]为结果序列
    for(int i = 0; i < n; i++) {
        cout << ans[arr[i]] << (i == n - 1 ? "" : " ");
    }
    cout << "\n";
}