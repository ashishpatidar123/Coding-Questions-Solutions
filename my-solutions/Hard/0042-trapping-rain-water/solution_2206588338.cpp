class Solution {
public:
    int trap(vector<int>& height) {

        int n = height.size();
        int left = 0;
        int right = n-1;

        int leftMax = 0;
        int rightMax = 0;
        int total = 0;

        while(left <= right){
            if(leftMax < rightMax){
                leftMax = max(leftMax, height[left]);
                total += leftMax - height[left];
                left++;
            }
            else{
                rightMax = max(rightMax, height[right]);
                total += rightMax - height[right];
                right--;
            }
        }

        return total;
        
    }
};