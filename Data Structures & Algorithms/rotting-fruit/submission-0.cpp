class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        int m = grid.size(); // rows
        int n = grid[0].size(); // cols

        int fresh = 0;  // total fres
        queue<pair<int,int>> q; // stores 2 wale ka {i, j}

        for(int i = 0; i < m; i++){
            for(int j = 0; j < n; j++){
                if(grid[i][j] == 1) fresh++; // count fresh
                if(grid[i][j] == 2) q.push({i,j}); // q mein rotten
            }
        }

        int dr[] = {1, -1, 0, 0}; // 4 dirxns
        int dc[] = {0, 0, 1, -1};

        int minutes = 0;
        while(!q.empty()){
            int size = q.size(); // how many ruined at this level
            bool rottenThisMin = false; // is level par rot kr sakenge ya nahi

            while(size--){
                auto [r, c] = q.front(); // rottens i, j
                q.pop();

                for(int k = 0; k < 4; k++){
                    int nr = r + dr[k];
                    int nc = c + dc[k]; // agal bagal

                    if(nr >= 0 && nr < m && nc >= 0 && nc < n 
                    && grid[nr][nc] == 1){ // bagal mein fres
                        grid[nr][nc] = 2; // make rotten
                        fresh--;

                        q.push({nr, nc});
                        rottenThisMin = true;
                    }
                }
            }
            if(rottenThisMin) minutes++; // add mins
        }
        return (fresh == 0) ? minutes : -1;
    }
};
