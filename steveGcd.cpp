#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int findIdxThroughBinarySearch(vector<long long >& exact_pair,int idx){

    int low=1;
    int high=exact_pair.size()-1;

    while(low<=high){

        int mid=low+(high-low)/2;

        if(exact_pair[mid]>=idx){

            high=mid-1;

        }else{
            low=mid+1;
        }

    }

    return low;

}

void calculateGCDPairs(const vector<int>& arr) {
    if (arr.empty()) return;

    // Step 1: Find the maximum element to bound our sieve
    int max_val = 0;
    for (int num : arr) {
        max_val = max(max_val, num);
    }

    // Initialize frequency array
    vector<long long> freq(max_val + 1, 0);
    for (int num : arr) {
        freq[num]++;
    }

    // exact_pairs[g] will store the number of pairs with GCD exactly equal to g
    vector<long long> exact_pairs(max_val + 1, 0);

    // Step 2: Iterate backwards from max_val down to 1
    for (int g = max_val; g >= 1; --g) {
        
        long long C = 0; // Count of elements that are multiples of g
        
        // Count how many numbers in the array are multiples of g
        // We step by 'g' each time: g, 2g, 3g...
        for (int mult = g; mult <= max_val; mult += g) {
            C += freq[mult];
        }

        // Calculate maximum possible pairs we can form using these multiples
        // Formula: C * (C - 1) / 2
        long long possible_pairs = (C * (C - 1)) / 2;

        // Step 3: Inclusion-Exclusion Principle
        // Subtract pairs whose GCD is a strict multiple of g (2g, 3g, 4g...)
        // Since we are iterating backwards, exact_pairs for all multiples are already computed
        for (int mult = 2 * g; mult <= max_val; mult += g) {
            // cout<<mult<<" ";
            possible_pairs -= exact_pairs[mult];
        }
        

        // What remains is exactly the pairs with GCD = g
        exact_pairs[g] = possible_pairs;
    }

    // Print the results for verification
    int sum=0;
    for (int g = 1; g <= max_val; ++g) {
        // if (exact_pairs[g] > 0) {
        //     cout << "Pairs with GCD " << g << ": " << exact_pairs[g] << "\n";
        // }
        sum+=exact_pairs[g];

        exact_pairs[g]=sum;
    }

    // for(int i=0;i<=max_val;i++){
    //     cout<<i<<" : "<<exact_pairs[i]<<endl;
    // }

    cout<<findIdxThroughBinarySearch(exact_pairs,5);


}

int main() {
    // The exact array from the example
    vector<int> arr = {4,4,2,1};
    
    cout << "Calculating Exact GCD Pairs:\n";
    cout << "----------------------------\n";
    calculateGCDPairs(arr);
    
    return 0;
}