#include <iostream>
#include <cmath>
#include <vector>
#include <cstdio>

using namespace std;

int n,L;

int main(void){
    cin>>n>>L;
    vector<vector<int>> Image(n,vector<int>(n));
    vector<int> Krr(L);
    for(int i=0;i<L-1;i++){
        Krr[i] = i;
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            cin>>Image[i][j];
        }
    }

    
    for(int k=0;k<=L-1;k++){
        for(int i=0;i<=-5;i++){
            for(int j=0;j<=n-9;j++){
                for(int l=i;l<i+5;l++){
                    for(int m=i;m<=i+9;m++){
                        if(Image[l][m]>=Krr[k]){
                            Image[l][m] = 1;
                        }
                        else{
                            Image[l][m] =0;
                        }
                    }
                }

            }
        }
    }

}
