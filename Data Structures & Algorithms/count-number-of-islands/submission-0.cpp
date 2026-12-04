class Solution {
public:
    void dfs(int i, int j, vector<vector<char>>& grid){
        int m = grid.size();
        int n = grid[0].size();
        if(i < 0 || i >= m || j < 0 || j >= n || grid[i][j] == '0') return; 

        grid[i][j] = '0'; // make water i.e vis
        dfs(i+1, j, grid);
        dfs(i-1, j, grid);
        dfs(i, j-1, grid);
        dfs(i, j+1, grid);
    }
    
    int numIslands(vector<vector<char>>& grid) {
        int m = grid.size(); // rows
        int n = grid[0].size(); // cols

        int islands = 0;
        for(int i = 0; i < m; i++){
            for(int j = 0; j < n; j++){
                if(grid[i][j] == '1'){
                    islands++; // island begins
                    dfs(i, j, grid); // agal bagal ko paani banao
                }
            }
        }
        return islands;
    }
};
