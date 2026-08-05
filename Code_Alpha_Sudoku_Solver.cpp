#include <iostream>
#include <vector>
#include <sstream>
using namespace std;

const int SIZE = 9;
const int EMPTY_CELL = 0;

// ===========================================================
//                     GRID DISPLAY HELPERS
// ===========================================================

void printGrid(const vector<vector<int>> &grid)
{
    cout << "\n";
    for (int row = 0; row < SIZE; row++)
    {
        if (row % 3 == 0 && row != 0)
            cout << "------+-------+------\n";

        for (int col = 0; col < SIZE; col++)
        {
            if (col % 3 == 0 && col != 0)
                cout << "| ";

            if (grid[row][col] == EMPTY_CELL)
                cout << ". ";
            else
                cout << grid[row][col] << " ";
        }
        cout << "\n";
    }
    cout << "\n";
}

// ===========================================================
//                     VALIDATION LOGIC
// ===========================================================

// Checks whether 'num' can legally be placed at grid[row][col]
// according to standard Sudoku rules: no repeat in the row,
// column, or the 3x3 subgrid that contains this cell.
bool isValid(const vector<vector<int>> &grid, int row, int col, int num)
{
    // Row check
    for (int c = 0; c < SIZE; c++)
        if (grid[row][c] == num)
            return false;

    // Column check
    for (int r = 0; r < SIZE; r++)
        if (grid[r][col] == num)
            return false;

    // 3x3 subgrid check
    int boxRowStart = (row / 3) * 3;
    int boxColStart = (col / 3) * 3;

    for (int r = boxRowStart; r < boxRowStart + 3; r++)
        for (int c = boxColStart; c < boxColStart + 3; c++)
            if (grid[r][c] == num)
                return false;

    return true;
}

// Finds the next empty cell (scanning left-to-right, top-to-bottom).
// Returns true and sets row/col if found, false if the grid is full.
bool findEmptyCell(const vector<vector<int>> &grid, int &row, int &col)
{
    for (row = 0; row < SIZE; row++)
        for (col = 0; col < SIZE; col++)
            if (grid[row][col] == EMPTY_CELL)
                return true;
    return false;
}

//                  RECURSIVE BACKTRACKING SOLVER

// Classic backtracking:
//   1. Find the next empty cell. If none exist, the grid is solved.
//   2. Try digits 1-9 in that cell.
//   3. If a digit is valid, place it and recurse.
//   4. If the recursive call succeeds, we're done.
//   5. If it fails, undo the placement (backtrack) and try the
//      next digit.
//   6. If no digit works, return false so the caller backtracks.

bool solveSudoku(vector<vector<int>> &grid)
{
    int row, col;

    // Base case: no empty cells left means the puzzle is solved
    if (!findEmptyCell(grid, row, col))
        return true;

    for (int num = 1; num <= 9; num++)
    {
        if (isValid(grid, row, col, num))
        {
            grid[row][col] = num; // place the digit

            if (solveSudoku(grid)) // recurse
                return true;

            grid[row][col] = EMPTY_CELL; // backtrack: undo and try next digit
        }
    }

    return false; // triggers backtracking in the caller
}

// ===========================================================
//                     PUZZLE VALIDATION
// ===========================================================

// Checks that the starting puzzle itself doesn't already break
// the rules (e.g. two 5s in the same row from user input).
bool isInitialGridValid(vector<vector<int>> &grid)
{
    for (int r = 0; r < SIZE; r++)
    {
        for (int c = 0; c < SIZE; c++)
        {
            int num = grid[r][c];
            if (num == EMPTY_CELL) continue;

            grid[r][c] = EMPTY_CELL;      // temporarily remove it
            bool ok = isValid(grid, r, c, num);
            grid[r][c] = num;             // put it back

            if (!ok) return false;
        }
    }
    return true;
}

// ===========================================================
//                        INPUT HANDLING
// ===========================================================

int readIntInRange(const string &prompt, int lo, int hi)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value && value >= lo && value <= hi)
            return value;

        cout << "  [Error] Please enter a whole number between " << lo << " and " << hi << ".\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

// Lets the user manually enter a 9x9 grid, row by row,
// space-separated, using 0 for empty cells.
vector<vector<int>> inputGridManually()
{
    vector<vector<int>> grid(SIZE, vector<int>(SIZE, EMPTY_CELL));

    cout << "\nEnter the grid row by row (9 numbers per row, space separated).\n";
    cout << "Use 0 for empty cells.\n\n";

    for (int row = 0; row < SIZE; row++)
    {
        while (true)
        {
            cout << "Row " << (row + 1) << ": ";
            string line;
            cin.ignore();
            getline(cin, line);
            stringstream ss(line);

            vector<int> values;
            int num;
            while (ss >> num) values.push_back(num);

            bool validRow = (values.size() == SIZE);
            if (validRow)
                for (int v : values)
                    if (v < 0 || v > 9) validRow = false;

            if (!validRow)
            {
                cout << "  [Error] Enter exactly 9 numbers between 0-9. Try again.\n";
                continue;
            }

            for (int col = 0; col < SIZE; col++)
                grid[row][col] = values[col];
            break;
        }
    }
    return grid;
}

// A classic sample puzzle so the user can try the solver immediately
vector<vector<int>> sampleGrid()
{
    return {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };
}

// ===========================================================
//                          MAIN
// ===========================================================
int main()
{
    cout << "-------------------------------------\n";
    cout << "          SUDOKU SOLVER SYSTEM        \n";
    cout << "-------------------------------------\n";

    cout << "\n1. Use a sample puzzle\n";
    cout << "2. Enter my own puzzle\n";
    int choice = readIntInRange("Enter your choice (1-2): ", 1, 2);

    vector<vector<int>> grid = (choice == 1) ? sampleGrid() : inputGridManually();

    cout << "\nPuzzle to solve:";
    printGrid(grid);

    if (!isInitialGridValid(grid))
    {
        cout << "This puzzle is invalid — it already breaks Sudoku rules (duplicate in a row, column or box).\n";
        return 0;
    }

    if (solveSudoku(grid))
    {
        cout << "Solved successfully!\n";
        printGrid(grid);
    }
    else
    {
        cout << "No solution exists for this puzzle.\n";
    }

    return 0;
}