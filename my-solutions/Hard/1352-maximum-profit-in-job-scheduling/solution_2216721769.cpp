class Solution {
    struct job{
        int s;int e; int p;
    };
public:
    int jobScheduling(vector<int>& startTime, vector<int>& endTime, vector<int>& profit) {

      int n = startTime.size();
      vector<job>jobs;
      jobs.reserve(n);
      // storing so that we can sort using end time 
      for(int i=0; i<n; i++){
        jobs.push_back({startTime[i], endTime[i], profit[i]});
      }  
      sort(jobs.begin(), jobs.end(), [](const job& a, const job& b){
        return a.e < b.e;
      });

      vector<int>temp;
      temp.reserve(n);
        // storing end time to do binary search to find the job's index which ends before the current start time
      for(const job& j : jobs){
        temp.push_back(j.e);
      }

      vector<long long int>dp(n+1,0);
      for(int i=0; i<n; i++){
        int k = upper_bound(temp.begin(), temp.begin()+i, jobs[i].s) - temp.begin();

        long long int skip = dp[i];
        long long int take = dp[k] + jobs[i].p;

        dp[i+1] = max(take, skip);
      }

      return dp[n];
    }
};