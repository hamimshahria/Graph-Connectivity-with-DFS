#include <stdio.h>
#define MAX 100
int adj[MAX + 1][MAX + 1];
int visited[MAX + 1];
int n;
void dfs(int u)
{
    visited[u] = 1;
    printf("%d ", u);
    for (int v = 1; v <= n; v++) {
        if (adj[u][v] && !visited[v]) {
            dfs(v);
        }
    }
}
int main(void)
{
    int m, u, v;
    printf("Number of vertices: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
        printf("Vertex count must be between 1 and %d.\n", MAX);
        return 1;
    }
    printf("Number of edges: ");
    if (scanf("%d", &m) != 1 || m < 0) {
        printf("Invalid edge count.\n");
        return 1;
    }

    printf("Enter each edge as two vertices (u v):\n");
    for (int i = 0; i < m; i++) {
        if (scanf("%d %d", &u, &v) != 2 || u < 1 || u > n || v < 1 || v > n) {
            printf("Bad edge. Vertices must be between 1 and %d.\n", n);
            return 1;
        }
        adj[u][v] = 1;
        adj[v][u] = 1;
    }
    printf("\nDFS from vertex 1: ");
    dfs(1);
    printf("\n");
    int reached = 0;
    for (int i = 1; i <= n; i++) {
        if (visited[i]) reached++;
    }
    if (reached == n) {
        printf("All %d vertices were reached. The graph is CONNECTED.\n", n);
        return 0;
    }
    printf("Reached %d of %d vertices. The graph is DISCONNECTED.\n", reached, n);
    printf("Unreachable from vertex 1: ");
    for (int i = 1; i <= n; i++) {
        if (!visited[i]) printf("%d ", i);
    }
    printf("\n");
    int comp = 1;
    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            comp++;
            printf("New DFS from vertex %d (component %d): ", i, comp);
            dfs(i);
            printf("\n");
        }
    }
    printf("Total connected components: %d\n", comp);
    return 0;
}
