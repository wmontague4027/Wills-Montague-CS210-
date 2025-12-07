//
// Created by Manju Muralidharan on 11/22/25.
//

#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

// Directions for DFS (students must use these)
int dr[4] = {-1, 0, 1, 0};
int dc[4] = {0, 1, 0, -1};

// ----------------------------------------------------------
// DO NOT MODIFY: Maze generation
// ----------------------------------------------------------
void generateMaze(vector<vector<int>>& maze, int N, int M) {
    srand(time(0));

    for (int r = 0; r < N; r++) {
        for (int c = 0; c < M; c++) {
            int roll = rand() % 100;
            maze[r][c] = (roll < 70) ? 0 : 1;   // 0 = open, 1 = wall
        }
    }
}

// ----------------------------------------------------------
// DO NOT MODIFY: Choose a random boundary cell that is open
// ----------------------------------------------------------
pair<int,int> chooseBoundaryCell(const vector<vector<int>>& maze) {
    int N = maze.size();
    int M = maze[0].size();

    while (true) {
        int side = rand() % 4;
        int r, c;

        if (side == 0) {          // top row
            r = 0;
            c = rand() % M;
        } else if (side == 1) {   // bottom row
            r = N - 1;
            c = rand() % M;
        } else if (side == 2) {   // left column
            r = rand() % N;
            c = 0;
        } else {                  // right column
            r = rand() % N;
            c = M - 1;
        }

        if (maze[r][c] == 0) {
            return {r, c};
        }
    }
}

// ----------------------------------------------------------
// DO NOT MODIFY: Print the maze with S and E markers
// ----------------------------------------------------------
void printMaze(const vector<vector<int>>& maze,
               int ent_r, int ent_c,
               int exit_r, int exit_c)
{
    int N = maze.size();
    int M = maze[0].size();

    cout << "\nMaze:\n";
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < M; c++) {
            if (r == ent_r && c == ent_c) {
                cout << "S ";
            } else if (r == exit_r && c == exit_c) {
                cout << "E ";
            } else {
                cout << maze[r][c] << " ";
            }
        }
        cout << "\n";
    }
}

// ----------------------------------------------------------
// DO NOT MODIFY: Print the reconstructed path
// Students must fill parent[][] correctly during DFS
// ----------------------------------------------------------
void printPath(pair<int,int> exitcell,
               const vector<vector<int>>& parent_r,
               const vector<vector<int>>& parent_c,
               int ent_r, int ent_c)
{
    int r = exitcell.first;
    int c = exitcell.second;

    vector<pair<int,int>> path;

    // Walk backward from exit to entrance
    while (!(r == ent_r && c == ent_c)) {
        path.push_back({r, c});
        int pr = parent_r[r][c];
        int pc = parent_c[r][c];
        r = pr;
        c = pc;
    }
    path.push_back({ent_r, ent_c});

    cout << "\nPath from entrance to exit:\n";
    for (int i = path.size() - 1; i >= 0; i--) {
        cout << "(" << path[i].first << ", " << path[i].second << ")\n";
    }
}

// ----------------------------------------------------------
// STUDENTS IMPLEMENT DFS HERE
// Add arguments, return type, and logic
// ----------------------------------------------------------
bool dfs(int r, int c, vector<vector<int>>& maze, vector<vector<bool>>& visited,
         vector<vector<int>>& parent_r, vector<vector<int>>& parent_c,
         int exit_r, int exit_c) {

    // rows
    int N = maze.size();
    // columns
    int M = maze[0].size();

    // Base case: reached the exit
    if (r == exit_r && c == exit_c) {
        return true;
    }

    // Mark current cell as visited
    visited[r][c] = true;

    // row array checks for down and up out of bounds
    int dr[] = {-1, 1, 0, 0};
    // column array checks for outof bounds left and right
    // both of these check for visited as well as out of bounds
    int dc[] = {0, 0, -1, 1};

    // Explore all 4 directions
    for (int i = 0; i < 4; i++) {
        int new_r = r + dr[i];
        int new_c = c + dc[i];

        // Check if the new pos is a valid spot in the maze
        if (new_r >= 0 && new_r < N && new_c >= 0 && new_c < M &&
            maze[new_r][new_c] == 0 && !visited[new_r][new_c]) {

            // Set parent before recursing
            parent_r[new_r][new_c] = r;
            parent_c[new_r][new_c] = c;

            // Recursively check each location return true if new location is found
            if (dfs(new_r, new_c, maze, visited, parent_r, parent_c, exit_r, exit_c)) {
                return true;  // Path found
            }
        }
    }

    // No path found from this cell
    return false;


}
// extra helper function to print out the maze in 2d
// array format similar to gui
void printMazeWithPath(vector<vector<int>>& maze, int ent_r, int ent_c,
                       int exit_r, int exit_c, vector<vector<int>>& parent_r,
                       vector<vector<int>>& parent_c, bool found) {
    int N = maze.size();
    int M = maze[0].size();

    // Create a copy to mark the path
    vector<vector<char>> display(N, vector<char>(M));

    // First, fill with maze values
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (maze[i][j] == 1) {
                display[i][j] = '1';
            } else {
                display[i][j] = '0';
            }
        }
    }

    // Mark the entrance and exit
    display[ent_r][ent_c] = 'S';
    display[exit_r][exit_c] = 'E';


    // If path exists, mark it with '*'
    if (found) {
        int curr_r = exit_r;
        int curr_c = exit_c;

        // Trace back from exit to entrance using parent arrays
        while (!(curr_r == ent_r && curr_c == ent_c)) {
            int prev_r = parent_r[curr_r][curr_c];
            int prev_c = parent_c[curr_r][curr_c];


            // git remote add origin https://github.com/wmontague4027/Wills-Montague-CS210-.git
            //


            // Don't overwrite S or E
            if (!(prev_r == ent_r && prev_c == ent_c) &&
                !(prev_r == exit_r && prev_c == exit_c)) {
                display[prev_r][prev_c] = '*';
                }

            curr_r = prev_r;
            curr_c = prev_c;
        }
    }

    // Print the maze
    cout << "\nMaze:\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cout << display[i][j] << " ";
        }
        cout << "\n";
    }

    if (found) {
        cout << "\nPath exists! (marked with *)\n";
    } else {
        cout << "\nNo path exists.\n";
    }
}

// ----------------------------------------------------------
// MAIN PROGRAM (students add DFS calls and logic)
// ----------------------------------------------------------
int main() {
    int N, M;

    cout << "Enter maze dimensions N M: ";
    cin >> N >> M;

    vector<vector<int>> maze(N, vector<int>(M));
    generateMaze(maze, N, M);

    // Pick entrance and exit
    pair<int,int> entrance = chooseBoundaryCell(maze);
    pair<int,int> exitcell = chooseBoundaryCell(maze);

    while (exitcell == entrance) {
        exitcell = chooseBoundaryCell(maze);
    }

    int ent_r = entrance.first;
    int ent_c = entrance.second;
    int exit_r = exitcell.first;
    int exit_c = exitcell.second;

    // Display the maze
    printMaze(maze, ent_r, ent_c, exit_r, exit_c);

    // Students must use these
    vector<vector<bool>> visited(N, vector<bool>(M, false));
    vector<vector<int>> parent_r(N, vector<int>(M, -1));
    vector<vector<int>> parent_c(N, vector<int>(M, -1));

    bool found = dfs(ent_r, ent_c, maze, visited, parent_r, parent_c, exit_r, exit_c);

    // ------------------------------------------------------
    // STUDENT WORK:
    // If found, print the path
    // ------------------------------------------------------
    if (found) {
        printPath(exitcell, parent_r, parent_c, ent_r, ent_c);
    } else {
        cout << "\nNo path exists.\n";
    }

    return 0;
}