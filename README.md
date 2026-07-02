# K-Cycle Detection in a Graph

A C++ program that determines whether a directed graph (given as an adjacency matrix) contains a **simple cycle of exactly length `k`**, using backtracking.

## Description

This program reads a graph's adjacency matrix from a file along with a target cycle length `k`, then uses depth-first backtracking to search for a simple cycle (no repeated vertices) consisting of exactly `k` vertices. It tries every vertex as a possible starting point and, from each, recursively extends a path one unvisited neighbor at a time until the path reaches length `k`, at which point it checks whether the last vertex on the path has an edge back to the first — closing the cycle. It reports whether such a cycle exists anywhere in the graph.

## How It Works

- The graph is stored as an `n x n` adjacency matrix (`graf[i][j] == 1` means there's an edge from vertex `i` to vertex `j`).
- `ciklusProvjera` performs the recursive backtracking search:
  - **Base case**: once the current path (`ciklus`) has exactly `k` vertices, check whether there's an edge from the last vertex back to the first — if so, a `k`-cycle has been found.
  - **Recursive case**: for the current vertex, try every unvisited neighbor as the next step in the path, marking it visited and appending it to the path before recursing; backtrack (unmark and remove) if that branch doesn't lead to a solution.
- `main` tries starting the search from every vertex in the graph in turn (resetting the visited set and path each time), stopping as soon as any starting vertex yields a `k`-cycle.

## Requirements

- A C++ compiler (e.g. `g++`) supporting C++11 or later

## Build

```bash
g++ -O2 -o cycle_detector cycle_detector.cpp
```

## Usage

```bash
./cycle_detector
```

The program prompts for a filename:

```
Unesite ime datoteke:   # Enter the file name:
```

If the file can't be opened, it prints an error and exits:

```
Datoteka  ne postoji    # The file does not exist
```

Otherwise, it prints whether a cycle of length `k` was found:

```
Rjesenje: 1   # A k-cycle exists
Rjesenje: 0   # No k-cycle exists
```

## Input File Format

```
n k
<n x n adjacency matrix, digits with no separators per row>
```

- **First line**: `n` (number of vertices) and `k` (target cycle length), separated by whitespace
- **Following `n` lines**: the adjacency matrix, one row per line, with `n` digits (`0` or `1`) each — no spaces required between digits, since each character is read individually

### Example

For a 4-vertex graph where you want to check for a 3-cycle:

```
4 3
0110
0011
1001
0100
```

This describes a directed graph on vertices `0..3`, with `graf[i][j] = 1` meaning an edge from `i` to `j`, and searches for any simple directed cycle visiting exactly 3 vertices.

## Notes

- The algorithm looks for **simple** cycles only — every vertex in the cycle is distinct (enforced via the `posjeceni`/visited array).
- This is a brute-force backtracking search; for graphs with many vertices and edges, the worst-case runtime can grow quickly, since in principle every possible path of length `k` may need to be explored before ruling a cycle out.
- Self-loops (`graf[i][i] == 1`) aren't treated specially, but note that a length-1 "cycle" would only be found if `k == 1` and a vertex has a self-loop.

## License

Feel free to use, modify, and distribute this project. Consider adding an explicit license file (e.g. MIT) if you plan to share it publicly.
