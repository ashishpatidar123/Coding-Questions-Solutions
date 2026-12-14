class Solution {
public:
    long long countSubarrays(vector<int>& nums, int minK, int maxK) {

        int n = nums.size();
        int invalid = -1;
        int lastMin = -1;
        int lastMax = -1;
        long long int count = 0;
        for(int i=0; i<n; i++){
            if(nums[i] < minK || nums[i] > maxK){
                invalid = i;
            }
            if(nums[i] == minK) lastMin = i;
            if(nums[i] == maxK) lastMax = i;

            if(lastMin != -1 && lastMax != -1){
                count += max(0, min(lastMin, lastMax) - invalid);
            }
        }

        return count;
        
    }
};