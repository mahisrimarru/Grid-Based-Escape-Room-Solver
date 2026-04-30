/*
 * ============================================================
 *   ESCAPE ROOM PUZZLE SOLVER
 *   Student Project - C++ Console Application
 *   Algorithms: BFS (Breadth First Search) & DFS (Depth First Search)
 * ============================================================
 *
 *  Grid Legend:
 *   'S' = Start position
 *   'E' = Exit (goal)
 *   '#' = Wall (cannot pass)
 *   '.' = Free path
 *   'K' = Key (must collect to unlock door)
 *   'D' = Locked door (passable only after collecting key)
 *
 *  How to compile:
 *   g++ -o escape_room escape_room_solver.cpp
 *  How to run:
 *   ./escape_room
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <fstream>
#include <climits>

using namespace std;

// ── Grid dimensions (set when maze is loaded) ──────────────────────────────
int ROWS = 0;
int COLS = 0;

// ── The maze itself ─────────────────────────────────────────────────────────
vector<string> maze;

// ── Movement directions: Up, Down, Left, Right ──────────────────────────────
int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};
char dirName[] = {'U', 'D', 'L', 'R'};

// ── Simple struct to hold a position in the grid ────────────────────────────
struct Point {
    int r, c;
};

// ── BFS node: position + whether key has been collected ─────────────────────
struct BFSNode {
    int r, c;
    bool hasKey;
    int steps;
    vector<Point> path; // stores the actual path taken
};

// ── DFS node for iterative stack-based DFS ──────────────────────────────────
struct DFSNode {
    int r, c;
    bool hasKey;
    vector<Point> path;
};

// ── Result struct to store what each algorithm found ────────────────────────
struct Result {
    bool found;
    int steps;
    bool usedKey;
    vector<Point> path;
    string algorithmName;
};

// ── Forward declarations ─────────────────────────────────────────────────────
void printMaze();
void printMazeWithPath(const vector<Point>& path, char marker);
void loadHardcodedMaze(int choice);
bool loadMazeFromFile(const string& filename);
Result solveBFS();
Result solveDFS();
void printResult(const Result& res);
void compareResults(const Result& bfsRes, const Result& dfsRes);
void showMenu();
Point findChar(char ch);

// ============================================================
//   PRINT the maze as-is
// ============================================================
void printMaze() {
    cout << "\n  Current Maze:\n";
    cout << "  ";
    for (int c = 0; c < COLS; c++) cout << c % 10; // column index guide
    cout << "\n";

    for (int r = 0; r < ROWS; r++) {
        cout << r % 10 << " "; // row index guide
        for (int c = 0; c < COLS; c++) {
            char cell = maze[r][c];
            // give each cell type a readable symbol
            switch (cell) {
                case '#': cout << "\033[90m#\033[0m"; break;  // dark gray wall
                case 'S': cout << "\033[32mS\033[0m"; break;  // green start
                case 'E': cout << "\033[33mE\033[0m"; break;  // yellow exit
                case 'K': cout << "\033[36mK\033[0m"; break;  // cyan key
                case 'D': cout << "\033[31mD\033[0m"; break;  // red door
                default:  cout << cell; break;
            }
        }
        cout << "\n";
    }
    cout << "\n";
}

// ============================================================
//   PRINT maze with a solved path drawn on top
//   marker = '*' for BFS path, '+' for DFS path
// ============================================================
void printMazeWithPath(const vector<Point>& path, char marker) {
    // copy maze so we don't modify the original
    vector<string> display = maze;

    for (const Point& p : path) {
        char cell = display[p.r][p.c];
        // don't overwrite S, E, K, D markers
        if (cell == '.' || cell == 'K') {
            display[p.r][p.c] = marker;
        }
    }

    cout << "\n  Maze with path ('" << marker << "' = path taken):\n";
    cout << "  ";
    for (int c = 0; c < COLS; c++) cout << c % 10;
    cout << "\n";

    for (int r = 0; r < ROWS; r++) {
        cout << r % 10 << " ";
        for (int c = 0; c < COLS; c++) {
            char cell = display[r][c];
            switch (cell) {
                case '#': cout << "\033[90m#\033[0m"; break;
                case 'S': cout << "\033[32mS\033[0m"; break;
                case 'E': cout << "\033[33mE\033[0m"; break;
                case 'K': cout << "\033[36mK\033[0m"; break;
                case 'D': cout << "\033[31mD\033[0m"; break;
                case '*': cout << "\033[34m*\033[0m"; break; // blue BFS path
                case '+': cout << "\033[35m+\033[0m"; break; // magenta DFS path
                default:  cout << cell; break;
            }
        }
        cout << "\n";
    }
    cout << "\n";
}

// ============================================================
//   FIND where a given character is in the maze
// ============================================================
Point findChar(char ch) {
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            if (maze[r][c] == ch)
                return {r, c};
    return {-1, -1}; // not found
}

// ============================================================
//   CHECK if a cell is valid to move into
//   hasKey tells us whether door 'D' can be passed
// ============================================================
bool isValid(int r, int c, bool hasKey) {
    if (r < 0 || r >= ROWS || c < 0 || c >= COLS) return false; // out of bounds
    if (maze[r][c] == '#') return false;                          // wall
    if (maze[r][c] == 'D' && !hasKey) return false;              // locked door
    return true;
}

// ============================================================
//   LOAD one of the hardcoded sample mazes
// ============================================================
void loadHardcodedMaze(int choice) {
    maze.clear();

    if (choice == 1) {
        // Classic maze - key required to pass through door
        cout << "\n  [INFO] Loading Classic maze...\n";
        maze = {
            "##########",
            "#S.......#",
            "#.######.#",
            "#.#K.....#",
            "#.#.####.#",
            "#...#D...#",
            "####.###.#",
            "#....#..E#",
            "#........#",
            "##########"
        };
    } else if (choice == 2) {
        // Simple maze - straightforward path, no door
        cout << "\n  [INFO] Loading Simple maze...\n";
        maze = {
            "######",
            "#S...#",
            "###.##",
            "#K..##",
            "#.####",
            "#....E",
            "######"
        };
    } else if (choice == 3) {
        // Tricky maze - multiple dead ends, door at tricky spot
        cout << "\n  [INFO] Loading Tricky maze...\n";
        maze = {
            "############",
            "#S..#.....E#",
            "#.#.#.####.#",
            "#.#...#K#..#",
            "#.#####.#.##",
            "#.......D..#",
            "############"
        };
    } else {
        cout << "  [ERROR] Invalid maze choice.\n";
        return;
    }

    ROWS = maze.size();
    COLS = maze[0].size();
    cout << "  [OK] Maze loaded! Size: " << ROWS << "x" << COLS << "\n";
}

// ============================================================
//   LOAD maze from a text file
//   File format: each line is a row of the maze
// ============================================================
bool loadMazeFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "  [ERROR] Cannot open file: " << filename << "\n";
        return false;
    }

    maze.clear();
    string line;
    while (getline(file, line)) {
        if (!line.empty())
            maze.push_back(line);
    }
    file.close();

    if (maze.empty()) {
        cout << "  [ERROR] File is empty or invalid.\n";
        return false;
    }

    ROWS = maze.size();
    COLS = maze[0].size();
    cout << "  [OK] Maze loaded from file! Size: " << ROWS << "x" << COLS << "\n";
    return true;
}

// ============================================================
//   BFS - Breadth First Search
//   Guarantees shortest path from S to E
//   Uses a queue; explores level by level
// ============================================================
Result solveBFS() {
    Result result;
    result.found = false;
    result.steps = 0;
    result.usedKey = false;
    result.algorithmName = "BFS (Breadth First Search)";

    if (maze.empty()) {
        cout << "  [ERROR] No maze loaded!\n";
        return result;
    }

    Point start = findChar('S');
    Point exitPt = findChar('E');

    if (start.r == -1 || exitPt.r == -1) {
        cout << "  [ERROR] Start (S) or Exit (E) not found in maze!\n";
        return result;
    }

    // visited[r][c][hasKey] - we track key state too
    // hasKey = 0 (no key), hasKey = 1 (has key)
    vector<vector<vector<bool>>> visited(ROWS, vector<vector<bool>>(COLS, vector<bool>(2, false)));

    queue<BFSNode> q;

    // start node: at start position, no key, 0 steps, empty path
    BFSNode startNode;
    startNode.r = start.r;
    startNode.c = start.c;
    startNode.hasKey = false;
    startNode.steps = 0;
    startNode.path.push_back(start);

    q.push(startNode);
    visited[start.r][start.c][0] = true;

    while (!q.empty()) {
        BFSNode curr = q.front();
        q.pop();

        // reached the exit!
        if (curr.r == exitPt.r && curr.c == exitPt.c) {
            result.found = true;
            result.steps = curr.steps;
            result.usedKey = curr.hasKey;
            result.path = curr.path;
            return result;
        }

        // try all 4 directions
        for (int d = 0; d < 4; d++) {
            int nr = curr.r + dr[d];
            int nc = curr.c + dc[d];

            if (!isValid(nr, nc, curr.hasKey)) continue;

            bool newHasKey = curr.hasKey;

            // pick up key if stepping on it
            if (maze[nr][nc] == 'K') newHasKey = true;

            int keyState = newHasKey ? 1 : 0;

            if (!visited[nr][nc][keyState]) {
                visited[nr][nc][keyState] = true;

                BFSNode next;
                next.r = nr;
                next.c = nc;
                next.hasKey = newHasKey;
                next.steps = curr.steps + 1;
                next.path = curr.path;
                next.path.push_back({nr, nc});

                q.push(next);
            }
        }
    }

    // if we get here, no path was found
    return result;
}

// ============================================================
//   DFS - Depth First Search (Iterative using a stack)
//   Not guaranteed shortest path, but explores deeply
// ============================================================
Result solveDFS() {
    Result result;
    result.found = false;
    result.steps = 0;
    result.usedKey = false;
    result.algorithmName = "DFS (Depth First Search)";

    if (maze.empty()) {
        cout << "  [ERROR] No maze loaded!\n";
        return result;
    }

    Point start = findChar('S');
    Point exitPt = findChar('E');

    if (start.r == -1 || exitPt.r == -1) {
        cout << "  [ERROR] Start (S) or Exit (E) not found in maze!\n";
        return result;
    }

    // same visited logic as BFS - track key state
    vector<vector<vector<bool>>> visited(ROWS, vector<vector<bool>>(COLS, vector<bool>(2, false)));

    stack<DFSNode> s;

    DFSNode startNode;
    startNode.r = start.r;
    startNode.c = start.c;
    startNode.hasKey = false;
    startNode.path.push_back(start);

    s.push(startNode);

    while (!s.empty()) {
        DFSNode curr = s.top();
        s.pop();

        int keyState = curr.hasKey ? 1 : 0;

        // skip already visited states
        if (visited[curr.r][curr.c][keyState]) continue;
        visited[curr.r][curr.c][keyState] = true;

        // reached exit!
        if (curr.r == exitPt.r && curr.c == exitPt.c) {
            result.found = true;
            result.steps = curr.path.size() - 1; // steps = nodes - 1
            result.usedKey = curr.hasKey;
            result.path = curr.path;
            return result;
        }

        // explore all 4 neighbors
        for (int d = 0; d < 4; d++) {
            int nr = curr.r + dr[d];
            int nc = curr.c + dc[d];

            if (!isValid(nr, nc, curr.hasKey)) continue;

            bool newHasKey = curr.hasKey;
            if (maze[nr][nc] == 'K') newHasKey = true;

            int nks = newHasKey ? 1 : 0;
            if (!visited[nr][nc][nks]) {
                DFSNode next;
                next.r = nr;
                next.c = nc;
                next.hasKey = newHasKey;
                next.path = curr.path;
                next.path.push_back({nr, nc});
                s.push(next);
            }
        }
    }

    return result; // not found
}

// ============================================================
//   PRINT result of an algorithm run
// ============================================================
void printResult(const Result& res) {
    cout << "\n  ========================================\n";
    cout << "  Algorithm : " << res.algorithmName << "\n";
    cout << "  ========================================\n";

    if (!res.found) {
        cout << "  Status    : *** NO PATH FOUND ***\n";
        cout << "  (The exit may be unreachable with current maze.)\n\n";
        return;
    }

    cout << "  Status    : PATH FOUND!\n";
    cout << "  Steps     : " << res.steps << "\n";
    cout << "  Key Used  : " << (res.usedKey ? "Yes (collected key to unlock door)" : "No") << "\n";

    // print the path as coordinates
    cout << "  Path      : ";
    for (int i = 0; i < (int)res.path.size(); i++) {
        cout << "(" << res.path[i].r << "," << res.path[i].c << ")";
        if (i + 1 < (int)res.path.size()) cout << " -> ";
        // wrap long paths
        if ((i + 1) % 6 == 0 && i + 1 < (int)res.path.size())
            cout << "\n            ";
    }
    cout << "\n";
}

// ============================================================
//   COMPARE BFS and DFS results side by side
// ============================================================
void compareResults(const Result& bfsRes, const Result& dfsRes) {
    cout << "\n  ============================================================\n";
    cout << "              COMPARISON: BFS vs DFS\n";
    cout << "  ============================================================\n";
    cout << "  Metric            BFS                  DFS\n";
    cout << "  ----------------------------------------------------------\n";

    // found status
    cout << "  Path Found?       ";
    cout << (bfsRes.found ? "Yes                  " : "No                   ");
    cout << (dfsRes.found ? "Yes" : "No") << "\n";

    // steps
    cout << "  Steps Taken       ";
    if (bfsRes.found) cout << bfsRes.steps << "                    ";
    else cout << "N/A                  ";
    if (dfsRes.found) cout << dfsRes.steps;
    else cout << "N/A";
    cout << "\n";

    // key used
    cout << "  Key Used?         ";
    cout << (bfsRes.usedKey ? "Yes                  " : "No                   ");
    cout << (dfsRes.usedKey ? "Yes" : "No") << "\n";

    // path length
    cout << "  Path Length       ";
    if (bfsRes.found) cout << bfsRes.path.size() << " nodes               ";
    else cout << "N/A                  ";
    if (dfsRes.found) cout << dfsRes.path.size() << " nodes";
    else cout << "N/A";
    cout << "\n";

    cout << "  ----------------------------------------------------------\n";

    if (bfsRes.found && dfsRes.found) {
        if (bfsRes.steps < dfsRes.steps)
            cout << "  Winner (fewer steps): BFS - found SHORTER path!\n";
        else if (dfsRes.steps < bfsRes.steps)
            cout << "  Winner (fewer steps): DFS - found shorter path!\n";
        else
            cout << "  Both algorithms found paths with equal steps!\n";

        cout << "\n  Note: BFS always guarantees the SHORTEST path.\n";
        cout << "        DFS may find a longer path due to deep exploration.\n";
    }
    cout << "  ============================================================\n\n";
}

// ============================================================
//   SHOW the main menu
// ============================================================
void showMenu() {
    cout << "\n";
    cout << "  ****************************************************\n";
    cout << "  *      ESCAPE ROOM PUZZLE SOLVER                   *\n";
    cout << "  *      BFS & DFS Pathfinding | C++ Project         *\n";
    cout << "  ****************************************************\n";
    cout << "  1. Load Maze (Hardcoded Samples)\n";
    cout << "  2. Load Maze from File\n";
    cout << "  3. Solve using BFS (Breadth First Search)\n";
    cout << "  4. Solve using DFS (Depth First Search)\n";
    cout << "  5. Compare BFS vs DFS Results\n";
    cout << "  6. View Current Maze\n";
    cout << "  7. Exit\n";
    cout << "  ----------------------------------------------------\n";
    cout << "  Enter your choice: ";
}

// ============================================================
//   MAIN - Program entry point
// ============================================================
int main() {

    // store last results so we can compare later
    Result lastBFS, lastDFS;
    lastBFS.found = false;
    lastDFS.found = false;

    bool running = true;

    while (running) {
        showMenu();

        int choice;
        cin >> choice;

        switch (choice) {

            // ── Option 1: Load a hardcoded maze ──────────────────────
            case 1: {
                cout << "\n  Choose a maze:\n";
                cout << "    1. Classic  (10x10, key + door)\n";
                cout << "    2. Simple   (7x6, key, no door)\n";
                cout << "    3. Tricky   (6x12, multiple dead ends)\n";
                cout << "  Your choice: ";
                int mazeChoice;
                cin >> mazeChoice;
                loadHardcodedMaze(mazeChoice);

                // reset last results when maze changes
                lastBFS.found = false;
                lastDFS.found = false;
                break;
            }

            // ── Option 2: Load from file ──────────────────────────────
            case 2: {
                cout << "\n  Enter file name (e.g. maze.txt): ";
                string fname;
                cin >> fname;
                if (loadMazeFromFile(fname)) {
                    lastBFS.found = false;
                    lastDFS.found = false;
                }
                break;
            }

            // ── Option 3: BFS Solve ───────────────────────────────────
            case 3: {
                if (maze.empty()) {
                    cout << "\n  [ERROR] Please load a maze first (Option 1 or 2).\n";
                    break;
                }
                cout << "\n  Running BFS...\n";
                lastBFS = solveBFS();
                printResult(lastBFS);
                if (lastBFS.found) {
                    printMazeWithPath(lastBFS.path, '*');
                }
                break;
            }

            // ── Option 4: DFS Solve ───────────────────────────────────
            case 4: {
                if (maze.empty()) {
                    cout << "\n  [ERROR] Please load a maze first (Option 1 or 2).\n";
                    break;
                }
                cout << "\n  Running DFS...\n";
                lastDFS = solveDFS();
                printResult(lastDFS);
                if (lastDFS.found) {
                    printMazeWithPath(lastDFS.path, '+');
                }
                break;
            }

            // ── Option 5: Compare ─────────────────────────────────────
            case 5: {
                if (!lastBFS.found && !lastDFS.found) {
                    cout << "\n  [INFO] Run both BFS (Option 3) and DFS (Option 4) first.\n";
                } else {
                    compareResults(lastBFS, lastDFS);
                }
                break;
            }

            // ── Option 6: View current maze ───────────────────────────
            case 6: {
                if (maze.empty()) {
                    cout << "\n  [INFO] No maze loaded yet.\n";
                } else {
                    printMaze();
                }
                break;
            }

            // ── Option 7: Exit ────────────────────────────────────────
            case 7: {
                cout << "\n  Goodbye! Thanks for using Escape Room Solver.\n\n";
                running = false;
                break;
            }

            default: {
                cout << "\n  [ERROR] Invalid option. Please enter 1-7.\n";
                break;
            }
        }
    }

    return 0;
}

/*
 * ============================================================
 *  SAMPLE maze.txt content (save this as a text file to test):
 *
 *  ##########
 *  #S.......#
 *  #.######.#
 *  #.#K....##
 *  #.#.####.#
 *  #...#D...#
 *  ####.###.#
 *  #....#..E#
 *  #.######.#
 *  ##########
 *
 * ============================================================
 *  HOW BFS WORKS (brief explanation):
 *   - Start at 'S', add to a queue
 *   - Each step: take front of queue, check neighbors
 *   - If neighbor is valid (not wall, door passable), add to queue
 *   - Keep track of visited cells so we don't loop
 *   - First time we reach 'E' = shortest path found!
 *
 *  HOW DFS WORKS (brief explanation):
 *   - Start at 'S', add to a stack
 *   - Each step: take top of stack, check neighbors
 *   - Push unvisited valid neighbors onto stack
 *   - Goes DEEP first before backtracking
 *   - May not find shortest path, but finds A path
 *
 *  KEY + DOOR MECHANIC:
 *   - Both algorithms track whether 'K' has been collected
 *   - 'D' cells are treated as walls until key is picked up
 *   - This is handled in the visited[r][c][hasKey] 3D array
 * ============================================================
 */
