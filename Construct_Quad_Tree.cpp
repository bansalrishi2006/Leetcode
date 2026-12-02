class Solution {
public:
    Node* construct(vector<vector<int>>& grid) {
        return build(grid, 0, 0, grid.size());
    }

private:
    Node* build(const vector<vector<int>>& grid, int r, int c, int len) {
        if (isUniform(grid, r, c, len)) {
            return new Node(grid[r][c] == 1, true);
        }

        int half = len / 2;
        Node* topLeft = build(grid, r, c, half);
        Node* topRight = build(grid, r, c + half, half);
        Node* bottomLeft = build(grid, r + half, c, half);
        Node* bottomRight = build(grid, r + half, c + half, half);

        return new Node(true, false, topLeft, topRight, bottomLeft, bottomRight);
    }

    bool isUniform(const vector<vector<int>>& grid, int r, int c, int len) {
        int first = grid[r][c];
        for (int i = r; i < r + len; ++i) {
            for (int j = c; j < c + len; ++j) {
                if (grid[i][j] != first) {
                    return false;
                }
            }
        }
        return true;
    }
};
