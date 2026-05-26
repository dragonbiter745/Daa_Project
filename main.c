/* ============================================================
 * Mini Project: Delivery Route Cost Optimizer
 * Algorithm   : Floyd-Warshall (All-Pairs Shortest Paths)
 * Author      : Manash  |  USN: R24EI034
 * Date        : 27-05-2026
 * Description : Finds minimum delivery cost between all pairs
 *               of locations in a weighted directed graph.
 * ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* --- Constants --- */
#define MAX   100        /* Maximum number of vertices (locations) */
#define INF   99999      /* Represents no direct road between two locations */

/* ============================================================
 * Module 1: printMatrix
 * Purpose : Display the current distance matrix in a readable
 *           table format, showing INF for unreachable pairs.
 * Input   : dist[MAX][MAX] – shortest path matrix, V – vertex count
 * Output  : Prints to stdout
 * ============================================================ */
void printMatrix(int dist[MAX][MAX], int V) {
    printf("\n  Shortest Path Cost Matrix (rows = source, cols = dest):\n\n");
    printf("       ");
    for (int j = 0; j < V; j++)
        printf("  L%-4d", j);
    printf("\n       ");
    for (int j = 0; j < V; j++)
        printf("-------");
    printf("\n");

    for (int i = 0; i < V; i++) {
        printf("  L%d  |", i);
        for (int j = 0; j < V; j++) {
            if (dist[i][j] == INF)
                printf("   INF");
            else
                printf("  %4d", dist[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

/* ============================================================
 * Module 2: floydWarshall
 * Purpose : Core dynamic programming algorithm. Iterates over
 *           every intermediate vertex k and relaxes all (i,j)
 *           pairs through k if a shorter path is found.
 * Input   : graph[MAX][MAX] – adjacency matrix, V – vertex count
 * Output  : Prints the final shortest path matrix
 * ============================================================ */
void floydWarshall(int graph[MAX][MAX], int V) {
    /* Step 1: Copy input graph into the dist matrix.
     * dist[i][j] starts as the direct edge weight (or INF). */
    int dist[MAX][MAX];
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            dist[i][j] = graph[i][j];

    /* Step 2: Try each vertex k as an intermediate node.
     * For every pair (i, j), check if going via k is cheaper. */
    for (int k = 0; k < V; k++) {
        printf("  [Iteration k=%d] Considering Location %d as intermediate...\n", k, k);

        /* Step 3: Relax each pair (i, j) through intermediate k */
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                /* Only relax if paths i->k and k->j both exist */
                if (dist[i][k] != INF && dist[k][j] != INF) {
                    int via_k = dist[i][k] + dist[k][j];
                    if (via_k < dist[i][j]) {
                        dist[i][j] = via_k;  /* Found a cheaper route */
                    }
                }
            }
        }
    }

    /* Step 4: Check for negative weight cycles.
     * A negative value on the diagonal indicates one exists. */
    printf("\n  Checking for negative weight cycles...\n");
    int has_neg_cycle = 0;
    for (int i = 0; i < V; i++) {
        if (dist[i][i] < 0) {
            printf("  WARNING: Negative cycle detected at Location %d!\n", i);
            has_neg_cycle = 1;
        }
    }
    if (!has_neg_cycle)
        printf("  No negative cycles found. Results are valid.\n");

    /* Step 5: Print the final all-pairs shortest path matrix */
    printMatrix(dist, V);
}

/* ============================================================
 * Module 3: printPath (helper for route tracing)
 * Purpose : Trace and print the actual shortest path between
 *           two locations using the predecessor matrix.
 * Input   : pred[MAX][MAX] – predecessor matrix, src, dst
 * Output  : Prints path as a sequence of location indices
 * ============================================================ */
void printPath(int pred[MAX][MAX], int src, int dst) {
    if (pred[src][dst] == -1) {
        printf("L%d", src);
        return;
    }
    printPath(pred, src, pred[src][dst]);
    printf(" -> L%d", dst);
}

/* ============================================================
 * Module 4: floydWarshallWithPath
 * Purpose : Extended Floyd-Warshall that also builds a
 *           predecessor matrix so actual routes can be printed.
 * Input   : graph[MAX][MAX], V, src, dst – query pair
 * Output  : Shortest cost and route between src and dst
 * ============================================================ */
void floydWarshallWithPath(int graph[MAX][MAX], int V, int src, int dst) {
    int dist[MAX][MAX];
    int pred[MAX][MAX];  /* pred[i][j] = last node before j on shortest i->j path */

    /* Initialise dist and predecessor matrices */
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            dist[i][j] = graph[i][j];
            pred[i][j] = (graph[i][j] != INF && i != j) ? i : -1;
        }
        dist[i][i] = 0;
    }

    /* Run Floyd-Warshall with predecessor tracking */
    for (int k = 0; k < V; k++) {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (dist[i][k] != INF && dist[k][j] != INF) {
                    int via_k = dist[i][k] + dist[k][j];
                    if (via_k < dist[i][j]) {
                        dist[i][j] = via_k;
                        pred[i][j] = pred[k][j];  /* Update predecessor */
                    }
                }
            }
        }
    }

    /* Print result for the queried pair */
    if (dist[src][dst] == INF) {
        printf("\n  No route exists from L%d to L%d.\n", src, dst);
    } else {
        printf("\n  Shortest route from L%d to L%d:\n", src, dst);
        printf("  Route  : ");
        printPath(pred, src, dst);
        printf("\n  Cost   : %d units\n\n", dist[src][dst]);
    }
}

/* ============================================================
 * Module 5: runDemo
 * Purpose : Built-in demo with a preset 4-location delivery
 *           network so the program can be tested instantly.
 * ============================================================ */
void runDemo(void) {
    /*
     *  Demo network (4 delivery locations):
     *
     *       L0 --10--> L1
     *       |           |
     *       6           3
     *       v           v
     *       L3 <--4-- L2
     *       L3 --5 -> L1  (cheaper via L3)
     *
     *  Adjacency matrix (INF = no direct road):
     *
     *          L0    L1    L2    L3
     *   L0  [   0,   10, INF,    6 ]
     *   L1  [ INF,    0,    3, INF ]
     *   L2  [ INF,  INF,    0,    4 ]
     *   L3  [ INF,    5, INF,    0 ]
     */
    int V = 4;
    int graph[MAX][MAX] = {
        {    0,   10, INF,   6 },
        {  INF,    0,   3, INF },
        {  INF,  INF,   0,   4 },
        {  INF,    5, INF,   0 }
    };

    printf("  === DEMO MODE: 4-Location Delivery Network ===\n\n");
    printf("  Locations: L0 (Warehouse), L1 (Hub A), L2 (Hub B), L3 (Hub C)\n");
    printf("  Direct road costs:\n");
    printf("    L0 -> L1 : 10,  L0 -> L3 : 6\n");
    printf("    L1 -> L2 : 3\n");
    printf("    L2 -> L3 : 4\n");
    printf("    L3 -> L1 : 5\n\n");

    printf("  Running Floyd-Warshall...\n");
    floydWarshall(graph, V);

    printf("  --- Route Query ---\n");
    floydWarshallWithPath(graph, V, 0, 2);
    floydWarshallWithPath(graph, V, 0, 3);
}

/* ============================================================
 * Module 6: main
 * Purpose : Entry point. Offers Demo mode or Custom input mode.
 * ============================================================ */
int main(void) {
    printf("\n");
    printf("  ╔══════════════════════════════════════════════════╗\n");
    printf("  ║   DELIVERY ROUTE COST OPTIMIZER                  ║\n");
    printf("  ║   Floyd-Warshall All-Pairs Shortest Paths        ║\n");
    printf("  ║   Author: Manash  |  USN: R24EI034               ║\n");
    printf("  ╚══════════════════════════════════════════════════╝\n\n");

    printf("  Select mode:\n");
    printf("    1. Demo   (preset 4-location network)\n");
    printf("    2. Custom (enter your own graph)\n");
    printf("  Choice: ");

    int choice;
    if (scanf("%d", &choice) != 1) choice = 1;

    if (choice == 1) {
        printf("\n");
        runDemo();
        return 0;
    }

    /* --- Custom input mode --- */
    int V;
    printf("\n  Enter number of delivery locations (2-%d): ", MAX);
    scanf("%d", &V);
    if (V < 2 || V > MAX) {
        printf("  Invalid number of locations.\n");
        return 1;
    }

    int graph[MAX][MAX];

    /* Initialise with INF; diagonal with 0 */
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            graph[i][j] = (i == j) ? 0 : INF;

    printf("\n  Enter number of roads (directed edges): ");
    int E;
    scanf("%d", &E);

    printf("  Enter each road as:  source  destination  cost\n");
    printf("  (Locations are numbered 0 to %d)\n\n", V - 1);

    for (int e = 0; e < E; e++) {
        int u, v, w;
        printf("  Road %d: ", e + 1);
        scanf("%d %d %d", &u, &v, &w);
        if (u < 0 || u >= V || v < 0 || v >= V) {
            printf("  Invalid location index. Skipping.\n");
            continue;
        }
        graph[u][v] = w;
    }

    printf("\n  Running Floyd-Warshall on your network...\n");
    floydWarshall(graph, V);

    /* Route query */
    char again = 'y';
    while (again == 'y' || again == 'Y') {
        int src, dst;
        printf("  Query shortest route — Source (0-%d): ", V - 1);
        scanf("%d", &src);
        printf("  Destination (0-%d): ", V - 1);
        scanf("%d", &dst);
        floydWarshallWithPath(graph, V, src, dst);
        printf("  Query another route? (y/n): ");
        scanf(" %c", &again);
    }

    printf("  Thank you. Exiting.\n\n");
    return 0;
}
