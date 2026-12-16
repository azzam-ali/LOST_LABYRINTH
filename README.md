# The Lost Labyrinth

A console adventure in C++. Escape a three-floor dungeon of 81 rooms, fight what lives in it, and get on the leaderboard.

## Build and run

Visual Studio: unzip the folder, open `LostLabyrinth.sln` and press Ctrl+F5.

g++: `g++ -std=c++14 main.cpp -o labyrinth` then run `labyrinth`.

The game creates `savegame.txt` and `leaderboard.txt` in the folder it is run from.

## How to play

1. **New Game**, enter a name. You start with six weapons and three potions.
2. Each turn shows the floor map, your health, a room description and the exits (North, South, East, West, Ladder).
3. Type an exit number to move. Monsters in a new room must be fought.
4. In a fight, pick a target and a weapon. A weapon matching the monster's weakness does double damage; one it resists does half. The monsters then take turns hitting back.
5. Find the Ancient Map to unlock DFS (exploration order of this floor, or of all 81 rooms) and BFS (shortest route to the next ladder or the exit).
6. Climb both ladders and beat the Warden to reach the exit.

In-game actions: `0` undo, `-1` quit to menu, `-2` inventory and sorting, `-3` quick heal, `-4` map, `-5` visit history, `-6` bestiary and AVL demo, `-7` save.

Score = 100 per kill + 10 per room + damage dealt - 20 per potion, plus 1000 and 5 per health point left if you escape.

## Where each concept is used

| Concept | File | Used for |
|---|---|---|
| 2D arrays | Dungeon.h | Floor layouts |
| Graph (adjacency list) | Graph.h | Corridors and ladders |
| DFS (recursive), BFS | MapTools.h | Map assistance |
| Singly linked list | Inventory.h | Inventory |
| Doubly linked list | VisitHistory.h | Room history, both directions |
| Circular linked list | MonsterRing.h | Monsters taking turns |
| Array stack | MoveStack.h | Undo |
| Linked stack | CombatLog.h | Combat log |
| Array queue (circular) | ArrayQueue.h | BFS |
| Linked queue | EncounterQueue.h | Monsters waiting to join a fight |
| AVL tree | AVLTree.h | Monster types |
| Hash table with chaining | Item.h | Item lookup by ID |
| Insertion sort | Inventory.h | Sort inventory by name or damage |
| Bubble sort | Stats.h | End-of-game statistics |
| Merge sort | Leaderboard.h | Leaderboard |
| File handling | SaveLoad.h, Leaderboard.h | Save/load and scores |

## Time complexity

| Operation | Best / average | Worst | Notes |
|---|---|---|---|
| Layout lookup `layout[f][r][c]` | O(1) | O(1) | |
| Graph add edge | O(1) | O(1) | Insert at list head |
| Graph has edge | O(d) | O(d) | d = exits of a room, at most 4 |
| DFS, BFS | O(V + E) | O(V + E) | V = 81 rooms; O(V) extra space |
| Inventory add, remove, find | O(n) | O(n) | |
| History record | O(1) | O(1) | Tail pointer |
| History traversal | O(n) | O(n) | |
| Ring add, advance | O(1) | O(1) | |
| Ring get, remove | O(n) | O(n) | n is at most 2 here |
| Array stack push, pop | O(1) | O(n) | Push shifts only when all 100 slots are full |
| Linked stack push, pop | O(1) | O(1) | |
| Queues enqueue, dequeue | O(1) | O(1) | |
| Hash insert, find, remove | O(1) | O(n) | Worst case: every ID in one chain |
| AVL insert, search, delete | O(log n) | O(log n) | Search of the root is O(1) |
| AVL rotation, height, balance factor | O(1) | O(1) | Height is stored in each node |
| AVL traversals | O(n) | O(n) | |
| Insertion sort | O(n) | O(n^2) | Best when already sorted |
| Bubble sort | O(n) | O(n^2) | Stops early if no swaps |
| Merge sort | O(n log n) | O(n log n) | O(n) extra space, stable |
| Save / load game | O(R + H) | O(R + H) | R = rooms, H = moves in history |
