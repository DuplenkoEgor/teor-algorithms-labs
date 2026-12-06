#include <iostream>

int n, m;
int matrixSumij[101][101] = {};
bool visited[101];
int visitedCount;

int edgeA[1001], edgeB[1001];   

void dfs(int v) {
    visited[v] = true;
    visitedCount++;

    for (int col = 1; col <= n; col++) {
        if (matrixSumij[v][col] == 1 && !visited[col]) {
            dfs(col);
        }
    }
}

int main() {
    std::cin >> n >> m;

    for (int k = 0; k < m; k++) {
        std::cin >> edgeA[k] >> edgeB[k];
        matrixSumij[edgeA[k]][edgeB[k]] = 1;
        matrixSumij[edgeB[k]][edgeA[k]] = 1;
    }

    for (int k = 0; k < m; k++) {
        int a = edgeA[k];
        int b = edgeB[k];

        matrixSumij[a][b] = 0;
        matrixSumij[b][a] = 0;

        for (int c = 1; c <= n; c++) {
            visited[c] = false;
        }
        visitedCount = 0;

        dfs(1);

        if (visitedCount < n) {
            std::cout << a << " " << b << std::endl;
            return 0;
        }

        matrixSumij[a][b] = 1;
        matrixSumij[b][a] = 1;
    }

    return 0;
}