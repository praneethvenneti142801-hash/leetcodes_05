class Solution {
    int row[9]{}, col[9]{}, box[9]{};
    const int FULL = (1 << 9) - 1;

    bool backtrack(vector<vector<char>>& board,
                   vector<pair<int, int>>& empty, int pos) {
        if (pos == empty.size()) return true;

        // Choose the empty cell with the fewest candidates.
        int best = pos, bestCount = 10;
        for (int i = pos; i < empty.size(); ++i) {
            auto [r, c] = empty[i];
            int b = (r / 3) * 3 + c / 3;
            int candidates = FULL & ~(row[r] | col[c] | box[b]);
            int count = __builtin_popcount(static_cast<unsigned>(candidates));
            if (count < bestCount) {
                bestCount = count;
                best = i;
            }
        }

        swap(empty[pos], empty[best]);
        auto [r, c] = empty[pos];
        int b = (r / 3) * 3 + c / 3;
        int candidates = FULL & ~(row[r] | col[c] | box[b]);

        while (candidates) {
            int bit = candidates & -candidates;
            candidates -= bit;

            board[r][c] = '1' + __builtin_ctz(static_cast<unsigned>(bit));
            row[r] |= bit;
            col[c] |= bit;
            box[b] |= bit;

            if (backtrack(board, empty, pos + 1)) return true;

            board[r][c] = '.';
            row[r] ^= bit;
            col[c] ^= bit;
            box[b] ^= bit;
        }

        swap(empty[pos], empty[best]);
        return false;
    }

public:
    void solveSudoku(vector<vector<char>>& board) {
        vector<pair<int, int>> empty;

        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                if (board[r][c] == '.') {
                    empty.push_back({r, c});
                } else {
                    int bit = 1 << (board[r][c] - '1');
                    row[r] |= bit;
                    col[c] |= bit;
                    box[(r / 3) * 3 + c / 3] |= bit;
                }
            }
        }

        backtrack(board, empty, 0);
    }
};