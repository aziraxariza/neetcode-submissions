class Solution {
public:
    int dfs(int i, int j, vector<vector<int>>& grid){
        int m = grid.size();
        int n = grid[0].size();
        if(i < 0 || i >= m || j < 0 || j >= n || grid[i][j] == 0) return 0;

        int area = 1; // shuru
        grid[i][j] = 0; // make paani

        area += dfs(i+1, j, grid);
        area += dfs(i-1, j, grid);
        area += dfs(i, j+1, grid);
        area += dfs(i, j-1, grid);

        return area;   
    }
    
    int maxAreaOfIsland(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size(); 

        int ans = 0;
        for(int i = 0; i < m; i++){
            for(int j = 0; j < n; j++){
                if(grid[i][j] == 1){
                    int area = dfs(i, j, grid); // area of curr island
                    ans = max(ans, area);
                }
            }
        }
        return ans;
    }
};
