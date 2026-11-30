class Solution {
public:
    bool canPartition(vector<int>& nums) {

        int n = nums.size();
        int total = 0;
        for(int i=0; i<n; i++){
            total+=nums[i];
        }
        if(total%2 !=0) return false;
        
        int sum = total/2;
        vector<bool>dp(sum+1,false);
        dp[0]=true;

        for(int i=0; i<n; i++){
            for(int j=sum; j>=nums[i]; j--){
                dp[j] = dp[j] || dp[j - nums[i]];
            }
        }

        return dp[sum];
    }
};