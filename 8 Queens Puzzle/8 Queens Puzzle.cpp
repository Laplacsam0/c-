#include <iostream>
#include <vector>
#include <string>
using namespace std;

// 八皇后問題 (回溯法)
// 功能: 列出所有合法的 8x8 棋盤擺法，並輸出總解數。
// 編譯 (範例):
//   g++ -std=c++17 -O2 -Wall -o eight_queens eight_queens.cpp
//   ./eight_queens

static const int N = 8;

// 輸出當前棋盤狀態
void print_board(const vector<int>& queens) {
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            if (queens[r] == c) cout << 'Q'; // 皇后位置
            else cout << '.';                 // 空格
        }
        cout << '\n';
    }
    cout << '\n';
}

// 回溯尋找所有合法皇后擺放方式
void solve(int row,
           vector<int>& queens,
           vector<bool>& col_used,       // 紀錄哪些欄已放置皇后
           vector<bool>& diag1_used,     // 紀錄「/」對角線 (r + c)
           vector<bool>& diag2_used,     // 紀錄「\\」對角線 (r - c + N - 1)
           long long& solutions,
           bool print_all = true) {
    if (row == N) {
        ++solutions;                     // 找到一組合法解
        if (print_all) print_board(queens);
        return;
    }

    for (int c = 0; c < N; ++c) {
        int d1 = row + c;
        int d2 = row - c + (N - 1);
        if (col_used[c] || diag1_used[d1] || diag2_used[d2]) continue; // 衝突檢查

        // 放置皇后
        queens[row] = c;
        col_used[c] = diag1_used[d1] = diag2_used[d2] = true;

        solve(row + 1, queens, col_used, diag1_used, diag2_used, solutions, print_all);

        // 回溯: 移除皇后
        col_used[c] = diag1_used[d1] = diag2_used[d2] = false;
    }
}

int main() {
    vector<int> queens(N, -1);                // 儲存每列皇后的位置
    vector<bool> col_used(N, false);          // 紀錄已使用的欄
    vector<bool> diag1_used(2 * N - 1, false);// 紀錄「/」對角線
    vector<bool> diag2_used(2 * N - 1, false);// 紀錄「\\」對角線
    long long solutions = 0;

    cout << "8 Queens Puzzle - All valid placements (" << N << "x" << N << " board)\n";
    cout << "Each solution is shown as N rows, each row with N characters:\n  Q = Queen, . = Empty\n\n";

    // 若只想要解的總數，請將 print_all_solutions 設為 false
    bool print_all_solutions = true;

    solve(0, queens, col_used, diag1_used, diag2_used, solutions, print_all_solutions);

    cout << "Total solutions: " << solutions << "\n";
    return 0;
}