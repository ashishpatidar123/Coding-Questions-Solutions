class Solution {
public:
    // to store the complete state, like for each city we can reach it at with any number of flights and with any cost
    struct State{
        long long int cost;
        int city;
        int count;

        State(long long int c, int u, int f):
            cost(c), city(u), count(f) {}
    };
    // comparator for queue, we need min heap
    struct Compare{
        bool operator()(const State& a, const State& b) const {
            return a.cost > b.cost;
        }
    };

    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {

        vector<vector<pair<int,int>>>graph(n);

        for(int i=0; i<flights.size(); i++){
            int u = flights[i][0];
            int v = flights[i][1];
            int p = flights[i][2];

            graph[u].push_back({v,p});
        }

        int limit = k+1; // the number of flights that can be used
        vector<vector<long long int>>costs(n, vector<long long int>(limit+1, INT_MAX));

        priority_queue<State, vector<State>, Compare>pq;
        // start from src with 0 cost and 0 flights used
        pq.emplace(0, src, 0);
        // cost to reach src is 0
        costs[src][0] = 0;

        while(!pq.empty()){
            auto [cost, city, count] = pq.top();
            pq.pop();

            // not considering the old cost, because we already have the best cost state
            if(cost != costs[city][count]){
                continue;
            }
            // return the cost if we have reached the dst
            if(city == dst){
                return cost;
            }
            // if we've used the required number of flights then this state will not be valid
            if(count == limit){
                continue;
            }

            for(const auto& [v,p] : graph[city]){
                // check nbrs, update their price
                int used = count+1;
                long long int price = cost + p;
                // if the price is better than use it and push to queue
                if(price < costs[v][used]){
                    costs[v][used] = price;
                    pq.emplace(price, v, used);
                }
            }
        }

        return -1;

        
    }
};