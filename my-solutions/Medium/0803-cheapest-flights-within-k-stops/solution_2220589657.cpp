class Solution {
public:
    struct State{
        long long int cost;
        int city;
        int count;

        State(long long int c, int u, int f):
            cost(c), city(u), count(f) {}
    };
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

        int limit = k+1;
        vector<vector<long long int>>costs(n, vector<long long int>(limit+1, INT_MAX));

        priority_queue<State, vector<State>, Compare>pq;

        pq.emplace(0, src, 0);

        costs[src][0] = 0;

        while(!pq.empty()){
            auto [cost, city, count] = pq.top();
            pq.pop();

            if(cost != costs[city][count]){
                continue;
            }

            if(city == dst){
                return cost;
            }

            if(count == limit){
                continue;
            }

            for(const auto& [v,p] : graph[city]){
                int used = count+1;
                long long int price = cost + p;

                if(price < costs[v][used]){
                    costs[v][used] = price;
                    pq.emplace(price, v, used);
                }
            }
        }

        return -1;

        
    }
};