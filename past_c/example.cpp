// Given an integer array nums (0-indexed) and two integers target and start, 
// find an index i such that nums[i] == target and abs(i - start) is minimized. 
// Note that abs(x) is the absolute value of x.

// Return abs(i - start).

// It is guaranteed that target exists in nums.

#include <iostream>
#include <vector>
#include <climits>
#include <math.h>
using namespace std;

int getMinDistance(vector<int>& nums, int target, int start) {
    int n = nums.size();
    int ans = INT_MAX;
    for (int i=0; i<n; i++) {
        if (nums[i] == target) {
            ans = min(ans, abs(i-start));
        }
    }
    return ans;
}
int main() {
    vector<int> nums = {1, 2, 5, 3, 4, 6, 5};
    int target = 5;
    int start = 3;
    cout << getMinDistance(nums, target, start);
    return 0;
}