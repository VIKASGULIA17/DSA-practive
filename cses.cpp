#include<iostream>
#include<vector>
#include<bits/stdc++.h>
using namespace std;



// void createSegmentTree(int i,int l,int r,vector<int> & segmentTree){

//     //base condition

//     if(l==r){

//     }

// }

void updatePointQuery(int idx,int val,int i,int l,int r,vector<long long> &segmentTree){

    //base condition

    if(l==r){

        segmentTree[i]+=val;
        return;

    }

    int mid=l+(r-l)/2;

    if(mid>=idx){
            //left case
        updatePointQuery(idx,val,2*i+1,l,mid,segmentTree);

    }
    else{

        updatePointQuery(idx,val,2*i+2,mid+1,r,segmentTree);

    }

    segmentTree[i]=segmentTree[2*i+1]+segmentTree[2*i+2];


}

//return value
long long sumQuery(int i,int start,int end,int l,int r,vector<long long> & segmentTree){

    //base conditoin 




    if(l<=start && end <= r){

        return segmentTree[i];

    }

    if(start > r || end < l){
        return 0;
    }

    int mid=start+(end-start)/2;

    long long left=sumQuery(2*i+1,start,mid,l,r,segmentTree);

    long long right=sumQuery(2*i+2,mid+1,end,l,r,segmentTree);

    return left+right;
    

}

int main(){

    
    int s;
    int k;

    cin>>s;
    cin>>k;

    vector<int> nums(s,0);

    for(int i=0;i<s;i++){
        cin>>nums[i];
    }

    
    vector<int> comp(nums.begin(),nums.end());

    vector<int> temp(nums.begin(),nums.end());

    sort(begin(comp), end(comp));
    comp.erase(unique(begin(comp), end(comp)), end(comp));

    for (long long i = 0; i < s; i++)
    {
        temp[i] = lower_bound(begin(comp), end(comp), nums[i]) - begin(comp);
    }

    int n=comp.size(); //max val
    

    vector<long long> segmentTree(4*(n+1),0);

    long long ans=0;

    vector<long long> res;

    for(int i=0;i<k;i++){

        int idx=temp[i];
        // cout<<comp[i]<<" ";

        //idx,val,i,l,r,segment
        updatePointQuery(idx,1,0,0,n-1,segmentTree);
        
        ans+= (sumQuery(0,0,n-1,idx+1,n-1,segmentTree));

        // int i,int start,int end,int l,int r,vector<int> & segmentTree

    }
    res.push_back(ans);

    for(int i=k;i<temp.size();i++){

        //prev idx

        int prev=temp[i-k];

        updatePointQuery(prev,-1,0,0,n-1,segmentTree);

        ans-= sumQuery(0,0,n-1,0,prev-1,segmentTree);

        int idx=temp[i];
        // cout<<comp[i]<<" ";

        updatePointQuery(idx,1,0,0,n-1,segmentTree);
        
        ans+= (sumQuery(0,0,n-1,idx+1,n-1,segmentTree));

        res.push_back(ans);
    }



    for(auto num:res){
        cout<<num<<" ";
    }
    cout<<endl;
    

}