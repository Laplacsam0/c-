#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
#include <algorithm>
using namespace std;

/*
Knight's Tour with Warnsdorff heuristic + backtracking fallback.
Compile: g++ -O2 knight_tour.cpp -o knight_tour
Run examples:
  ./knight_tour        (uses defaults 8x8 start 0 0)
  ./knight_tour 8 0 0  (boardSize startRow startCol)
*/

int N = 8; // board size (NxN)
const int dr[8] = {+2,+1,-1,-2,-2,-1,+1,+2};
const int dc[8] = {+1,+2,+2,+1,-1,-2,-2,-1};

// check inside board
inline bool inside(int r, int c) {
    return r >= 0 && r < N && c >= 0 && c < N;
}

// Count onward moves (degree) for Warnsdorff
int degree(const vector<vector<int>>& board, int r, int c) {
    int cnt = 0;
    for (int k=0;k<8;++k) {
        int nr = r + dr[k], nc = c + dc[k];
        if (inside(nr,nc) && board[nr][nc] == -1) ++cnt;
    }
    return cnt;
}

// Warnsdorff greedy: try to step by the least-degree rule; returns true if full tour found
bool warnsdorff_greedy(vector<vector<int>>& board, int r, int c, int step) {
    board[r][c] = step;
    if (step == N*N - 1) return true;

    // build list of possible moves with their degrees
    vector<pair<int, pair<int,int>>> moves; // (degree, (nr,nc))
    for (int k=0;k<8;++k) {
        int nr = r + dr[k], nc = c + dc[k];
        if (inside(nr,nc) && board[nr][nc] == -1) {
            moves.push_back({ degree(board, nr, nc), {nr,nc} });
        }
    }

    // sort by increasing degree (Warnsdorff)
    sort(moves.begin(), moves.end(),
         [](const auto &a, const auto &b){ return a.first < b.first; });

    // try moves in that order
    for (auto &mv : moves) {
        int nr = mv.second.first, nc = mv.second.second;
        if (warnsdorff_greedy(board, nr, nc, step+1)) return true;
    }

    // backtrack
    board[r][c] = -1;
    return false;
}

// Classic backtracking (DFS) — fallback if needed
bool backtrack_dfs(vector<vector<int>>& board, int r, int c, int step) {
    board[r][c] = step;
    if (step == N*N - 1) return true;

    // try all 8 moves (we can apply ordering by degree to help)
    vector<pair<int, pair<int,int>>> moves;
    for (int k=0;k<8;++k) {
        int nr = r + dr[k], nc = c + dc[k];
        if (inside(nr,nc) && board[nr][nc] == -1) {
            moves.push_back({ degree(board, nr, nc), {nr,nc} });
        }
    }
    // optional: sort by degree ascending (heuristic)
    sort(moves.begin(), moves.end(), [](const auto &a, const auto &b){ return a.first < b.first; });

    for (auto &mv: moves) {
        int nr = mv.second.first, nc = mv.second.second;
        if (backtrack_dfs(board, nr, nc, step+1)) return true;
    }

    board[r][c] = -1;
    return false;
}

int main(int argc, char* argv[]) {
    int sr = 0, sc = 0;
    if (argc >= 2) N = stoi(argv[1]);
    if (argc >= 4) {
        sr = stoi(argv[2]);
        sc = stoi(argv[3]);
    }
    if (!inside(sr, sc) || N <= 0) {
        cerr << "Invalid inputs. Usage: " << argv[0] << " [N startRow startCol]\n";
        return 1;
    }

    vector<vector<int>> board(N, vector<int>(N, -1));

    // First try Warnsdorff greedy (fast, often successful)
    bool ok = warnsdorff_greedy(board, sr, sc, 0);
    if (!ok) {
        // reset and fallback to classic backtracking with degree ordering
        for (auto &row : board) fill(row.begin(), row.end(), -1);
        ok = backtrack_dfs(board, sr, sc, 0);
    }

    if (!ok) {
        cout << "No tour found for N=" << N << " starting at (" << sr << "," << sc << ")\n";
        return 0;
    }

    // print board (numbers: step index 0..N*N-1)
    cout << "Found a tour for N=" << N << " starting at (" << sr << "," << sc << ")\n";
    for (int r=0;r<N;++r) {
        for (int c=0;c<N;++c) {
            cout << setw(4) << board[r][c];
        }
        cout << '\n';
    }

    return 0;
}
