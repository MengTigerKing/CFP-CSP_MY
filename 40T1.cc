#include <iostream>
#include <cmath>
#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

int n,m;//集合内元素的值域和询问个数

int main(void){
    cin>>n>>m;
    vector<int> arr(n);
    vector<vector<int>> Srr;//二维分别表示行数和下标
    vector<vector<int>> Trr;
    Srr.resize(m);
    Trr.resize(m);
    for(int i=0;i<n;i++){
        cin>>arr[i];
    }
    for(int i=0;i<m;i++){
        int num;
        cin>>num;
        Srr[i].resize(num);
        for(int j=0;j<num;j++){
            cin>>Srr[i][j];
        }
    }
    for(int i=0;i<m;i++){
        int num;
        cin>>num;
        Trr[i].resize(num);
        for(int j=0;j<num;j++){
            cin>>Trr[i][j];
        }
    }
    for(int i=0;i<m;i++){
        int SRes;
        int TRes;
        bool Same;
        bool CSame;
        int lengthS = Srr[i].size();
        int lengthT = Trr[i].size();
        SRes = arr[Srr[i][0]-1];
        TRes = arr[Trr[i][0]-1];
        for(int j=1;j<lengthS;j++){
            SRes ^=arr[Srr[i][j]-1];
        }
        for(int k=1;k<lengthT;k++){
            TRes ^=arr[Trr[i][k]-1];
        }
        if(TRes == SRes){
            CSame = true;
        }else{
            CSame = false;
        }
        sort(Srr[i].begin(),Srr[i].end());
        sort(Trr[i].begin(),Trr[i].end());
        if(lengthS != lengthT){
            Same = false;
        }
        else{
            Same = true;
            for(int l=0;l<lengthS;l++){
                if(Srr[i][l]!=Trr[i][l]){
                    Same = false;
                    break;
                }
            }
        }
        if(CSame == Same){
            cout<<"correct"<<endl;
        }
        else{
            cout<<"wrong"<<endl;
        }
    }
}
