class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        int n = nums.size();
        deque<int>q; // front will store the indices outside the window
        vector<int>ans;

        for(int i=0; i<n; i++){
            // removing all the indexes outside the window
            if(!q.empty() && q.front() <= i - k){
                q.pop_front();
            }
            // removing all the indexes which are smaller than the current number from the back because this cannot be a maximum after addition of the current number
            while(!q.empty() && nums[q.back()] <= nums[i]){
                q.pop_back();
            }
            q.push_back(i);
            // start pushing the results once we get the window of size k
            if(i >= k-1){
                ans.push_back(nums[q.front()]);
            }
        }

        return ans;
        
    }
};