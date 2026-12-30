# Basic RRT in PathLab

Start in [RRT.cpp](../src/planners/RRT.cpp). The stub returns an empty result
with status `NotImplemented`. The GUI will display “RRT not implemented” after
you set both endpoints, select RRT and run it. Keep your solver independent of SFML.

## First session

1. Watch [LaValle’s 2D animation](https://lavalle.pl/rrt/gallery_2drrt.html).
   Which vertex has the largest Voronoi cell? What does that do to its chance
   of being picked as the nearest vertex?
2. Read [the short algorithm description](https://lavalle.pl/rrt/about.html)
   and [Planning Algorithms §5.5](https://lavalle.pl/planning/node230.html).
   Start with nearest **vertex**, a straight segment and a fixed maximum step.
3. Work through one extension by hand. Use start (0, 0), sample (6, 8)
   and step size 5. The new point should be (3, 4). Try a sample closer
   than 5, then a duplicate. Decide how to avoid dividing by zero.
4. Practice with a vector of nodes and parent indices. A vector can reallocate
   on insertion, so avoid keeping references to elements across push_back.
   Start with a linear nearest-neighbor scan. Add randomness after fixed inputs work.

## Contract

[RRT.hpp](../src/planners/RRT.hpp) defines the input and output. The request
borrows the scene for one synchronous call. Do not retain its obstacle reference.
The sampling box encloses the start, goal and all obstacle vertices with
100 world units plus clearance on each side. Panning and zooming leave it unchanged.
This is a finite search region. Its edges are not physical obstacles.

Defaults are a seed of 42, 2,000 attempts, a maximum step of 30 world units
and a goal sampling probability of 0.05. These are starting values in the header.
Use a local seeded engine for repeatable debugging. Count rejected attempts
toward the limit. A long call blocks the window until it returns.

- Use `segmentHasClearance({a, b}, request.obstacles, request.clearance)`
  from [Clearance.hpp](../src/geometry/Clearance.hpp) on every extension,
  including the final connection to the goal. Touching is blocked even at
  zero radius. A zero-length segment checks a single endpoint.
- For a valid run, put the start at index 0 with parent 0. Append accepted
  nodes in order. Each parent must have a smaller index than its child.
- Return `Found` with a path of node indices from 0 to the exact goal.
  Start equal to goal can use a single valid node and path {0}.
- Return `BudgetExhausted` with the partial tree and an empty path when the
  limit is reached. Use `InvalidInput` for invalid settings or blocked endpoints.
- The [display adapter](../src/app/RRTDisplay.cpp) validates indices and path
  structure, computes path length and prepares line segments. Collision
  checks remain the solver's responsibility. Each playback step reveals one
  accepted edge. The root is already visible as the start marker.

## Build and check

From the repository root with CMake and C++17 installed, run
`./test.sh --core` for the SFML-free suite. With SFML 3 installed,
run `./test.sh` and `./run.sh demo_2e`. The display tests use hand-built
trees. They do not measure solver correctness.

Add solver tests in a separate executable linked to `pathlab_planners`.
Try goal bias 1 on an empty horizontal line, a wall crossing the middle of
an otherwise clear segment, identical endpoints, a blocked goal and a tiny
budget. Repeat the same seed in the same build. Check every returned edge
and verify that the parent chain matches the reported path.

In the demo, switch from Dijkstra to RRT and verify the old graph clears.
After a successful run, reset playback, step through the branches and check
that the path appears at the end. Repeat with an exhausted budget and check
that the goal never lights up. Compare success rate, path length and total
time across multiple seeds. A tree insertion and a graph expansion measure
different work.
