
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    // Initialize a 10x10 maze with walls.
    vector<vector<char> > maze(10, vector<char>(10, '#'));

    // Set the starting position at (1, 1).
    int currentRow = 1, currentCol = 1;
    maze[currentRow][currentCol] = 'a';

    // Store visited positions to support backtracking.
    vector<pair<int, int> > path;
    path.push_back(make_pair(currentRow, currentCol));

    // Track the current letter representing the progress.
    char currentLetter = 'a';

    // Initialize the random number generator.
    srand(time(nullptr));

    // Continue the process until the destination letter is reached.
    while (currentLetter != 'z') {

        // Find all unvisited cells adjacent to the current position.
        vector<pair<int, int> > adjacentCells;

        if (currentRow > 0 && maze[currentRow-1][currentCol] == '#') {
            adjacentCells.push_back(make_pair(currentRow-1, currentCol));
        }
        if (currentRow < 9 && maze[currentRow+1][currentCol] == '#') {
            adjacentCells.push_back(make_pair(currentRow+1, currentCol));
        }
        if (currentCol > 0 && maze[currentRow][currentCol-1] == '#') {
            adjacentCells.push_back(make_pair(currentRow, currentCol-1));
        }
        if (currentCol < 9 && maze[currentRow][currentCol+1] == '#') {
            adjacentCells.push_back(make_pair(currentRow, currentCol+1));
        }

        // If no unvisited adjacent cells exist, return to the previous position.
        if (adjacentCells.size() == 0) {

            if (path.size() <= 1) {
                break;
            }

            path.pop_back();

            currentRow = path.back().first;
            currentCol = path.back().second;

            continue;
        }

        // Randomly select one of the available adjacent cells.
        int randomIndex = rand() % adjacentCells.size();

        int nextRow = adjacentCells[randomIndex].first;
        int nextCol = adjacentCells[randomIndex].second;

        // Move to the selected cell and mark it as visited.
        maze[nextRow][nextCol] = ' ';
        currentLetter++;

        currentRow = nextRow;
        currentCol = nextCol;

        path.push_back(make_pair(currentRow, currentCol));
    }

    // Mark the final position as the destination.
    maze[currentRow][currentCol] = 'z';

    // Display the generated maze.
    cout << "Generated Maze:\n";
    cout << "Starting Point: a\n";
    cout << "Destination: z\n\n";

    for (int row = 0; row < maze.size(); row++) {
        for (int col = 0; col < maze[row].size(); col++) {
            cout << maze[row][col];
        }
        cout << endl;
    }

    return 0;
}
