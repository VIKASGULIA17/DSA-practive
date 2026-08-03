#include<iostream>
using namespace std;

int main(){

    int n=20;
    int k=4;
    int m=7;


    int max_seat=k*m;

    if(max_seat==n){
        cout<<"0";
    }

    if(max_seat<n){
        cout<<"-1";
    }

    int ans=0;

    for(int i=0;i<=min(k,n);i++){
        if(((k-i)*m)>=n-i){
            ans=i;
        }
    }

    cout<<ans;

}