# SL Tunnelbana Route Planner on DTEK-V

A route planner for Stockholm's metro (Tunnelbana) that runs entirely on the **DTEK-V**, a RISC-V development board. You pick a start station, a destination and a departure time using the board's switches and button, and the board computes the fastest route with a **time-dependent Dijkstra** search. The result is drawn on a 320×240 display.

Written in C, with no operating system and no standard library to lean on.

<!-- TODO: add a photo or GIF of the board showing a route, e.g.
![Route planner running on the DTEK-V](docs/demo.gif)
-->

## Features

- **All 7 Tunnelbana lines:** 10, 11, 13, 14, 17, 18 and 19
- **Time-dependent routing:** travel times depend on when you leave, because connections follow real departure times rather than fixed edge weights
- **Transfers between lines**, with margins for changing trains
- **Hardware user interface:** switches and a button pick stations and confirm choices; the selected option is highlighted on screen
- **Graphical screens:** menu screens are pre-rendered sprites, and the route result is drawn at runtime

## How it works

### Data
Timetable data comes from SL's GTFS feed via [Trafiklab](https://www.trafiklab.se/). <!-- TODO: describe preprocessing — e.g. "A preprocessing step filters the feed to the Tunnelbana lines and converts it into compact C arrays compiled into the program." -->

### Routing
<!-- TODO: adjust to match your implementation -->
The network is a graph of stations. In normal Dijkstra every edge has a fixed cost. Here, the cost of an edge depends on the time you arrive at its start: you have to wait for the next departure, then ride to the next station. Dijkstra still finds the earliest arrival, because waiting longer can never make you arrive earlier.

Each search:
1. Starts at the origin station at the chosen departure time.
2. Repeatedly takes the unvisited station with the earliest known arrival time.
3. For each outgoing connection, finds the next departure after that arrival (plus a transfer margin when changing lines) and updates the neighbour's arrival time if it improves.
4. Stops when the destination is reached and rebuilds the path.

### User interface
Each screen was designed at 320×240 and converted to sprites with KTH's `dtekv-sprite-packer` tool. Input screens use these sprites with a highlight drawn over the selected option. The route-result screen is drawn at runtime, since its content depends on the route.

## Performance

<!-- TODO: fill in with your measurements -->
| Metric | Value |
|---|---|
| Stations in graph | TODO |
| Connections / departures stored | TODO |
| Typical route computation time | TODO |
| Worst-case route computation time | TODO |
| Memory used by timetable data | TODO |

## Building and running

This project requires the DTEK-V board and the toolchain and board support files from KTH's course, which are **not included** in this repository.



## Project structure



## Known limitations and next steps

- Only the Tunnelbana lines are covered (no buses, trams or commuter trains)
- Transfer margins are fixed; dynamic margins depending on the station are planned
- The timetable data is static and compiled into the program

## Acknowledgements

- Timetable data: SL via [Trafiklab](https://www.trafiklab.se/) <!-- TODO: check the data licence and credit it as required -->
- DTEK-V board, toolchain and `dtekv-sprite-packer`: KTH Royal Institute of Technology

## Author

[Your name] — Computer Engineering student, KTH
