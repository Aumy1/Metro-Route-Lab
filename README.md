# Metro Route Lab

A compact C++17 transit route planner for a fictional city network. It uses Dijkstra's shortest-path algorithm to find the minimum travel time and reconstruct the itinerary. Station names and travel times are illustrative, not real transit data.

## Run

```sh
c++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o metro
./metro "Old Port" "Mountain"
./metro --test
```

Expected example:

```text
Fastest route: 13 minutes
Old Port -> Central -> Market -> Mountain
```

Run `./metro` for interactive station selection. The graph is undirected, uses positive travel times, and handles unknown and disconnected stations.

## Design

- Weighted adjacency lists model station connections.
- A min-priority queue selects the next shortest-distance station.
- A predecessor map reconstructs the full path.
- Built-in tests check route length, path reconstruction, reverse travel, same-station journeys, unreachable stations and invalid weights.

Created as a C++ learning project with AI-assisted development.
