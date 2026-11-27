#include <iostream>
#include <cmath>

using namespace std;

int n;
float arr[110];
int crr[110];
int a;
float b;
int c;

int main(void){
    cin >> n ;

    for(int i =0 ;i<n;i++){
        cin >> arr[i]; 
    }
    for(int i =0 ;i<n;i++){
        a = arr[i];
        b = round((arr[i]-a)*10);
        if(b==5){
            if(a%2 ==0){
                c = a ;
            }
            else{
                c = a + 1 ;
            }
        }
        else if(b<5&&b>=0){
            c = a;
        }
        else if(b>5&&b<=9){
            c = a + 1;
        }
        crr[i] = c;
    }

    for(int i=0;i<n;i++){
        if(i==n-1){
            cout<<round(arr[i])<<endl; 
            break;   
        }
        cout<<round(arr[i])<<" "; 
    }
    for(int i =0;i<n;i++){
        if(i==n-1){
            cout<<crr[i];     
            break;
        }
        cout<<crr[i]<<" ";
    }
}


