# Delivery Route Cost Optimizer
### Floyd-Warshall All-Pairs Shortest Paths
**Author:** Manash | **USN:** R24EI034 | **Course:** B24CI0405 – DAA Lab, IV Semester

---

## Contents

| File | Description |
|---|---|
| `main.c` | Full C implementation with comments |
| `visualizer.html` | Interactive browser-based visualizer |
| `README.md` | This file |

---

## Running the C Program

### Compile
```bash
gcc main.c -o route_optimizer
```

### Run
```bash
./route_optimizer        # Linux / macOS
route_optimizer.exe      # Windows
```

### Modes
- **Demo mode (1):** Preset 4-location network runs instantly.
- **Custom mode (2):** Enter your own V locations and E roads.

### Sample session (custom mode)
```
Select mode: 2
Enter number of delivery locations: 4
Enter number of roads: 5
Road 1: 0 1 10
Road 2: 0 3 6
Road 3: 1 2 3
Road 4: 2 3 4
Road 5: 3 1 5
```

---

## Using the Visualizer

1. Open `visualizer.html` in any modern browser (Chrome, Edge, Firefox).
2. Select a **preset** or enter your own graph (locations + edges).
3. Click **▶ Run** to animate the algorithm, or **⏭ Step** to go one step at a time.
4. After the run completes, use the **Route Query** panel to find the cheapest delivery route between any two locations.
5. The graph highlights the route in purple, and the distance matrix updates live.

---

## Algorithm Summary

Floyd-Warshall solves the **All-Pairs Shortest Paths (APSP)** problem.

```
for k = 0 to V-1:          // try each intermediate node
  for i = 0 to V-1:
    for j = 0 to V-1:
      if dist[i][k] + dist[k][j] < dist[i][j]:
        dist[i][j] = dist[i][k] + dist[k][j]
```

| | Complexity |
|---|---|
| Time (all cases) | O(V³) |
| Space | O(V²) |

---

## References
- R. W. Floyd, "Algorithm 97: Shortest Path," *CACM*, 1962.
- T. H. Cormen et al., *Introduction to Algorithms*, 4th ed., MIT Press, 2022.
