class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        int n = nums.size();
        deque<int>q; // stores indices, kept in decreasing order of their value
        vector<int>ans;

        for(int i=0; i<n; i++){
            // removing all the indexes outside the window from the front
            if(!q.empty() && q.front() <= i - k){
                q.pop_front();
            }
            // removing all the indexes which are smaller than the current number from the back because nums[i] appears larger and appear later, so those smaller elements can never be the maximum for this window or any future window
            while(!q.empty() && nums[q.back()] <= nums[i]){
                q.pop_back();
            }
            q.push_back(i);
            // start pushing the results once we get the window of size k and since we have maintained the deque in decreasing order, the front will always hold the maximum
            if(i >= k-1){
                ans.push_back(nums[q.front()]);
            }
        }

        return ans;
        
    }
};