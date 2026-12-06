/*
130. 被围绕的区域

给你一个 m x n 的矩阵 board ，由若干字符 'X' 和 'O' 组成，捕获 所有 被围绕的区域：

连接：一个单元格与水平或垂直方向上相邻的单元格连接。
区域：连接所有 'O' 的单元格来形成一个区域。
围绕：如果一个区域中的所有 'O' 单元格都不在棋盘的边缘，则该区域被包围。这样的区域 完全 被 'X' 单元格包围。
通过 原地 将输入矩阵中的所有 'O' 替换为 'X' 来 捕获被围绕的区域。你不需要返回任何值。
*/
#include <bits/stdc++.h>
using namespace std;

void dfs(vector<vector<char>>& board, int i, int j) {
    int m = board.size(), n = board[0].size();
    if(i < 0 || i >= m || j < 0 || j >= n || board[i][j] == 'X' || board[i][j] == '#') return;
    // 用#表示未被围绕的O区域
    board[i][j] = '#';
    dfs(board, i - 1, j);
    dfs(board, i + 1, j);
    dfs(board, i, j - 1);
    dfs(board, i, j + 1);
}

void solve(vector<vector<char>>& board) {
    int m = board.size(), n = board[0].size();
    if(m <= 2 || n <= 2) return;
    for(int i = 0; i < m; i++) {
        for(int j = 0; j < n; j++) {
            if((i == 0  || j == 0 || j == n - 1 || i == m - 1) && board[i][j] == 'O') dfs(board, i, j);
        }
    }
    for(int i = 0; i < m; i++) {
        for(int j = 0; j < n; j++) {
            if(board[i][j] == 'O') board[i][j] = 'X';
            if(board[i][j] == '#') board[i][j] = 'O';
        }
    }
}

int main() {
    vector<vector<char>> board = {{'X', 'X', 'X', 'X'}, {'X', 'O', 'O', 'X'}, {'X', 'X', 'O', 'X'}, {'X', 'O', 'X', 'X'}};
    solve(board);
    for(auto& it : board) {
        for(char c : it) cout << c << " ";
        cout << "\n";
    }
    return 0;
}