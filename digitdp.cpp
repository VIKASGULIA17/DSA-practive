#include<iostream>
#include<vector>
#include<string>
#include<cstring>

using namespace std;

string r;
int target_sum;

int dp[20][2][200];


int solve(int idx,bool tight,int curr_sum){

    if(idx==r.length()){
        if(curr_sum==target_sum){
            return 1;
        }
        return 0;
    }

    if(dp[idx][tight][curr_sum]!=-1){
        return dp[idx][tight][curr_sum];
    }

    int last_digit=tight?r[idx]-'0':9;

    int ans=0;

    for(int i=0;i<=last_digit;i++){
        bool next_tight=tight && (i==last_digit);

        ans+=(solve(idx+1,next_tight,curr_sum+i));
    }

    return dp[idx][tight][curr_sum]=ans;

}

int main(){

    r="312";
    target_sum=8;

    memset(dp,-1,sizeof(dp));

    int res=solve(0,1,0);
    cout<<res<<" ";
    
    // cout<<"hello world";
}
