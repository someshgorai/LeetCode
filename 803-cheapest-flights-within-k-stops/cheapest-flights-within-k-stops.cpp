class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        vector<vector<pair<int, int>>> adj(n);
        for (auto flight : flights) {
            adj[flight[0]].push_back({flight[1], flight[2]});
        }

        queue<vector<int>> q;
        vector<int> cost(n, 1e9);

        q.push({0, src, 0});
        cost[src] = 0;

        while (!q.empty()) {
            auto temp = q.front();
            int spend = temp[2];
            int stops = temp[0];
            int city  = temp[1]; 
            q.pop();

            if (stops > k ) {
                continue;
            }

            for (auto flight : adj[city]) {
                int nextCity = flight.first;
                int price    = flight.second;
                if (price + spend < cost[nextCity]) {
                    cost[nextCity] = price + spend;
                    q.push({stops + 1, nextCity, cost[nextCity]});
                }
            }
        }

        return cost[dst] == 1e9 ? -1 : cost[dst];
    }
};
