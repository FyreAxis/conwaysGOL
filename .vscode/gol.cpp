//we need access to the console and vectors
#include <iostream>
#include <vector>

using namespace std;
class GameOfLife {

    private:

    //holds our cells where true is alive
    vector<vector<bool>> board;
    //used as a copy for scratch paper
    vector<vector<bool>> tempBoard;
    //calculates the result of a cycle
    //and updates the board accordingly

    void updateBoard() {
    //a given cell will be set to living or dead
    //in the temp board according to existing conditions
    //of that given cell in the current board
    //this is done for all cells
        cout << rowCount(board) << " " << colCount(board) << "\n";
        cout << rowCount(tempBoard) << " " << colCount(tempBoard) << "\n";
        for (int i = 0; i < rowCount(board); i++)
        {
            for (int j = 0; j < colCount(board); j++)
            {
                setCell(tempBoard, i, j, cellFate(i, j));
            }
        }
        //replace board with newly calculate board
        copyBoard(tempBoard, board);
    }

    //copy from source to the destination
    void copyBoard(vector<vector<bool>> source,
    vector<vector<bool>> dest) {
        for (int i = 0; i < rowCount(dest); i++)
        {
            for (int j = 0; j <  colCount(dest); j++)
            {
                setCell(dest, i, j, getCell(source, i, j));
            }
        }
    }

    //returns whether a cell would live or die
    //given its position
    bool cellFate(int row, int col) {
        //keep track of neighbors for each cell
        bool alive = getCell(board, row, col);
        int livingNeighbors = 0;
        //update by checking neighbors
        for (int i = -1; i <= 1; i++)
        {
            for (int j = -1; j <= 1; j++)
            {
                //if alive
                if (getCell(board, row + i, col + j))
                {
                    livingNeighbors++; //then keep track of it
                }
            }
        }
        //cell fate found by analyzing results
        //first check what happens to a living cell
        //will live (or be born) = true
        //will die = false
        if (alive) {
            //underpopulation case
            if (livingNeighbors > 2) { return false; }
            //survival case
            else if (livingNeighbors == 2 || livingNeighbors == 3)
            {
                return true;
            }
            //overpopulation case
            else if (livingNeighbors > 3) { return false; }
            //may not be necessary, preliminary error handling
            else { return false; }
        }
        //check what happens to a dead cell
        else
        {
            //reproduction case
            if (livingNeighbors == 3)
            {
                return true;
            }
            //may not be necessary, preliminary error handling
            return false;
        }
    }

    public:

    GameOfLife(int rows, int cols, int seed) {
        //populates existing 1x1 boards
        //into arrays of a given size
        for (int i = 0; i < rows; i++)
        {
            //create one row at a time
            vector<bool> tempRow;
            for (int j = 0; j < cols; j++)
            {
                tempRow.push_back(false);
            }
            //then insert the rows
            board.push_back(tempRow);
            tempBoard.push_back(tempRow);
        }
        //assigns random living cells
        //given an amount equal to seed
        seedBoard(seed);
    }

    //sets a cell to living or dead
    //given its location on a given board
    //and a status (alive = true, dead = false)
    void setCell(vector<vector<bool>> &boardToSet,
    int row, int col, bool status)
    { boardToSet.at(row).at(col) = status; }

    //returns a cell's status given its
    //location on a given board
    bool getCell(vector<vector<bool>> boardToGet,
    int row, int col) 
    {
        if (row < 0 || row > rowCount(boardToGet) ||
        col < 0 || col > colCount(boardToGet)) //if invalid
        { return false; } //then not alive
        return boardToGet.at(row).at(col); //if valid, return status
    }

    int rowCount(vector<vector<bool>> boardToSize) { return boardToSize.size(); }
    int colCount(vector<vector<bool>> boardToSize) { return boardToSize.at(0).size(); }

    void seedBoard(int amount) { //add random living
    //current implementation does <= of seeds
        int i = 0;
        printBoard(board);
        while (i < amount && i < rowCount(board) * colCount(board))
        {
            //get a random row and col
            int randRow = rand() % rowCount(board);
            int randCol = rand() % colCount(board);
            //if that position is unpopulated
            if (!getCell(board, randRow, randCol))
            { setCell(board, randRow, randCol, true); } //populate it
            i++;
        }
        printBoard(board);
    }

    //prints a given board from the object
    void printBoard(vector<vector<bool>> printableBoard) {
        for (int i = 0; i < rowCount(printableBoard); i++)
        {
            for (int j = 0; j < colCount(printableBoard); j++)
            {
                //print # in populated
                if (getCell(printableBoard, i, j)) { cout << "X"; }
                //and nothing in unpopulated
                else { cout << "O"; }
            }
            //finish the row
            cout << "\n";
        }
    }

    //simulates a given number of cycles
    //and prints the boards
    void simulate(int cycles) {
        //cycle 0
        cout << "Start: \n";
        printBoard(board);
        //remaining of cycles
        for (int currentGen = 0; currentGen < cycles; currentGen++) {
            updateBoard();
            cout << "Generation: " << currentGen << "\n";
            printBoard(board);
        }
    }
};

int main() {
    int rows, cols, seed, cycles = 1;
    cout << "Please enter rows: ";
    cin >> rows;
    cout << "Please enter columns: ";
    cin >> cols;
    cout << "Please enter seed: ";
    cin >> seed;
    cout << "Please enter cycles: ";
    cin >> cycles;

    GameOfLife game1(rows, cols, seed);
    game1.simulate(cycles);

    return 0;
}