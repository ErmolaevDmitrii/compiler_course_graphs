# Graph CFG task for compilers course

The program reads an adjacency list, adds `Start` and `End`, checks for cycles, prints a topological order, and exports the graph and its dominator and postdominator trees as Graphviz DOT files.

# Build and run

Requires CMake 3.20+ and a C++23 compiler.

```sh
cmake -S . -B build
cmake --build build
./build/compiler_course_graphs input.txt
```
