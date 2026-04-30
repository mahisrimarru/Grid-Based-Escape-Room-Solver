# 🔐 Escape Room Puzzle Solver
### C++ Console Application | BFS & DFS Pathfinding

---

## 📋 Project Overview

This is a student-level C++ console application that simulates an **Escape Room** using a 2D grid maze. The program finds paths from a **Start (S)** to an **Exit (E)** using two classic graph traversal algorithms:

- **BFS** — Breadth First Search (guarantees shortest path)
- **DFS** — Depth First Search (explores deeply, may find longer path)

The maze includes a **Key (K)** and **Locked Door (D)** mechanic — you must collect the key before passing through the door.

---

## 🗂️ Files Included

```
escape_room_project/
├── escape_room_solver.cpp   ← Main source code (fully commented)
├── maze.txt                 ← Sample maze file for file-load option
└── README.md                ← This file
```

---

## 🧩 Grid Legend

| Symbol | Meaning                              |
|--------|--------------------------------------|
| `S`    | Start position                       |
| `E`    | Exit (goal)                          |
| `#`    | Wall (cannot pass through)           |
| `.`    | Free path                            |
| `K`    | Key (collect to unlock the door)     |
| `D`    | Locked door (passable only with key) |

---

## ⚙️ How to Compile

### On Linux / macOS (Terminal)
```bash
g++ -o escape_room escape_room_solver.cpp
./escape_room
```

### On Windows (Command Prompt with MinGW)
```cmd
g++ -o escape_room.exe escape_room_solver.cpp
escape_room.exe
```

### On Windows (with Code::Blocks / Dev-C++)
1. Open Code::Blocks or Dev-C++
2. Create a new **Empty Project**
3. Add `escape_room_solver.cpp` to the project
4. Click **Build & Run**

> ✅ No external libraries needed. Uses only standard C++ (`#include <iostream>`, `<vector>`, `<queue>`, `<stack>`, etc.)

---

## 🖥️ Menu Options

When you run the program, you'll see:

```
****************************************************
*      ESCAPE ROOM PUZZLE SOLVER                   *
*      BFS & DFS Pathfinding | C++ Project         *
****************************************************
1. Load Maze (Hardcoded Samples)
2. Load Maze from File
3. Solve using BFS (Breadth First Search)
4. Solve using DFS (Depth First Search)
5. Compare BFS vs DFS Results
6. View Current Maze
7. Exit
```

### Recommended Flow:
1. Press `1` → Choose a maze (Classic recommended for first try)
2. Press `6` → View the loaded maze
3. Press `3` → Solve with BFS, see path on grid
4. Press `4` → Solve with DFS, see path on grid
5. Press `5` → Compare both results side by side

---

## 🗺️ Sample Mazes

### Classic (10×10) — Key + Door
```
##########
#S.......#
#.######.#
#.#K.....#
#.#.####.#
#...#D...#
####.###.#
#....#..E#
#........#
##########
```

### Simple (6×7) — Straightforward
```
######
#S...#
###.##
#K..##
#.####
#....E
######
```

### Tricky (6×12) — Dead Ends
```
############
#S..#.....E#
#.#.#.####.#
#.#...#K#..#
#.#####.#.##
#.......D..#
############
```

---

## 🔬 How the Algorithms Work

### BFS (Breadth First Search)
- Uses a **queue** (FIFO)
- Explores all neighbors level by level
- **Guarantees the shortest path**
- Visits more cells but optimal result

### DFS (Depth First Search)
- Uses a **stack** (LIFO)
- Goes as deep as possible before backtracking
- **Does NOT guarantee shortest path**
- May find a longer route but uses less memory in some cases

### Key/Door Mechanic
Both algorithms track `hasKey` as part of their state:
```
visited[row][col][hasKey]   // 3D boolean array
```
This ensures the algorithms correctly handle paths that require collecting the key before opening the door.

---

## 📊 Sample Output (BFS vs DFS Comparison)

```
============================================================
            COMPARISON: BFS vs DFS
============================================================
Metric            BFS                  DFS
----------------------------------------------------------
Path Found?       Yes                  Yes
Steps Taken       13                   23
Key Used?         No                   Yes
Path Length       14 nodes             24 nodes
----------------------------------------------------------
Winner (fewer steps): BFS - found SHORTER path!

Note: BFS always guarantees the SHORTEST path.
      DFS may find a longer path due to deep exploration.
============================================================
```

---

## 📁 Using maze.txt (Custom Maze)

1. Edit `maze.txt` with any text editor
2. Use only: `S`, `E`, `#`, `.`, `K`, `D`
3. Make sure every row is the same length
4. Run the program → Choose option `2` → Type `maze.txt`

---

## 👨‍🎓 Academic Notes

- **Time Complexity**: BFS and DFS are both O(V × 2) where V = rows × cols (the ×2 is for key states)
- **Space Complexity**: O(V) for visited array + O(V) for queue/stack
- **Data Structures Used**: `std::queue`, `std::stack`, `std::vector`, `struct`

---

## 🐛 Known Limitations

- Console colors may not display on older Windows terminals (use Windows Terminal or VS Code terminal)
- Very large mazes (100×100+) may be slow due to path copying in nodes
- Only one key and one door supported per maze

---

*Project created for educational purposes — C++ Algorithms & Data Structures*

---

## 🌐 Running the HTML Visualizer (No Install Needed!)

The `index.html` file is a **fully self-contained visual demo** — no server, no install, no dependencies.

### ▶️ Option 1 — Just Double-Click
1. Open your file explorer
2. Navigate to the `escape_room_project/` folder
3. Double-click `index.html`
4. It opens directly in your browser ✅

### ▶️ Option 2 — VS Code with Live Server (Recommended)

**Step 1:** Install the **Live Server** extension in VS Code
- Open VS Code → press `Ctrl+Shift+X`
- Search: `Live Server` (by Ritwick Dey)
- Click **Install**

**Step 2:** Open the project folder
- File → Open Folder → select `escape_room_project/`

**Step 3:** Right-click `index.html` in the file explorer sidebar
- Click **"Open with Live Server"**
- Browser opens at `http://127.0.0.1:5500/index.html` ✅

### ▶️ Option 3 — VS Code Simple Browser (No extensions)
1. Open `index.html` in VS Code
2. Press `Ctrl+Shift+P` → type `Simple Browser`
3. Select **"Simple Browser: Show"**
4. Paste the file path or use the Live Server URL ✅

---

## 🎮 How to Use the HTML Visualizer

| Step | Action |
|------|--------|
| 1 | Click **Classic / Simple / Tricky** to pick a maze |
| 2 | Click **BFS** or **DFS** toggle to pick an algorithm |
| 3 | Drag the **Speed** slider (Slow ↔ Fast) |
| 4 | Click **SOLVE** — watch the animation! |
| 5 | Switch algorithm, click **Reset**, then **SOLVE** again |
| 6 | After running both, see the **BFS vs DFS compare panel** |

### Color Guide
- 🟦 **Blue cells** = BFS visited / path
- 🟩 **Green cells** = DFS visited / path  
- 🚪 Start &nbsp; 🏁 Exit &nbsp; 🗝️ Key &nbsp; 🔒 Locked Door

---

