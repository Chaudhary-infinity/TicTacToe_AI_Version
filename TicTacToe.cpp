#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
using namespace std;

class Board
{
protected:
    char **board;

public:
    Board()
    {
        board = new char*[3];
        for (int i = 0; i < 3; i++)
            board[i] = new char[3];

        resetBoard();
    }

    void resetBoard()
    {
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                board[i][j] = ' ';
    }

    void displayBoard()
    {
        cout << endl;
        cout << "   1   2   3" << endl;
        for (int i = 0; i < 3; i++)
        {
            cout << i + 1 << "  ";
            for (int j = 0; j < 3; j++)
            {
                cout << board[i][j];
                if (j < 2)
                    cout << " | ";
            }
            cout << endl;
            if (i < 2)
                cout << "  ---|---|---" << endl;
        }
        cout << endl;
    }

    bool isMovesLeft()
    {
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (board[i][j] == ' ')
                    return true;
        return false;
    }

    bool checkWin(char player)
    {
        for (int i = 0; i < 3; i++)
        {
            if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
                return true;

            if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
                return true;
        }

        if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
            return true;

        if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
            return true;

        return false;
    }

    ~Board()
    {
        for (int i = 0; i < 3; i++)
            delete[] board[i];
        delete[] board;
    }
};

class ScoreBoard
{
private:
    int xWins;
    int oWins;
    int draws;

public:
    ScoreBoard()
    {
        xWins = 0;
        oWins = 0;
        draws = 0;
        load();
    }

    void addWin(char player)
    {
        if (player == 'X')
            xWins++;
        else
            oWins++;
    }

    void addDraw()
    {
        draws++;
    }

    void show()
    {
        cout << endl;
        cout << "----- SCORE BOARD -----" << endl;
        cout << "Player X Wins: " << xWins << endl;
        cout << "Player O Wins: " << oWins << endl;
        cout << "Draws: " << draws << endl;
        cout << "-----------------------" << endl;
        cout << endl;
    }

    void save()
    {
        ofstream file("scores.txt");
        if (file.is_open())
        {
            file << xWins << endl;
            file << oWins << endl;
            file << draws << endl;
            file.close();
        }
    }

    void load()
    {
        ifstream file("scores.txt");
        if (file.is_open())
        {
            file >> xWins;
            file >> oWins;
            file >> draws;
            file.close();
        }
    }
};

class TicTacToe : public Board
{
private:
    char currentPlayer;
    ScoreBoard score;

public:
    TicTacToe()
    {
        srand(time(0));
        currentPlayer = 'X';
    }

    void switchPlayer()
    {
        if (currentPlayer == 'X')
            currentPlayer = 'O';
        else
            currentPlayer = 'X';
    }

    bool makeMove(int r, int c)
    {
        r--;
        c--;

        if (r < 0 || r > 2 || c < 0 || c > 2)
            return false;

        if (board[r][c] != ' ')
            return false;

        board[r][c] = currentPlayer;
        return true;
    }

    void randomMove()
    {
        int r, c;
        do
        {
            r = rand() % 3;
            c = rand() % 3;
        } while (board[r][c] != ' ');

        board[r][c] = 'O';
    }

    void simpleAI()
    {
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (board[i][j] == ' ')
                {
                    board[i][j] = 'O';
                    if (checkWin('O'))
                        return;
                    board[i][j] = ' ';
                }
            }
        }
        randomMove();
    }

    void saveGame()
    {
        ofstream file("game.txt");
        if (file.is_open())
        {
            file << currentPlayer << endl;
            for (int i = 0; i < 3; i++)
            {
                for (int j = 0; j < 3; j++)
                    file << board[i][j];
                file << endl;
            }
            file.close();
        }
    }

    bool loadGame()
    {
        ifstream file("game.txt");
        if (!file.is_open())
            return false;

        file >> currentPlayer;
        file.ignore();

        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
                file.get(board[i][j]);
            file.ignore();
        }

        file.close();
        return true;
    }

    void play1v1()
    {
        resetBoard();
        currentPlayer = 'X';

        while (true)
        {
            displayBoard();
            cout << "Player " << currentPlayer << " enter row and column (1-3) or 0 0 to save: ";
            int r, c;
            cin >> r >> c;

            if (r == 0 && c == 0)
            {
                saveGame();
                cout << "Game Saved" << endl;
                break;
            }

            if (!makeMove(r, c))
            {
                cout << "Invalid move" << endl;
                continue;
            }

            if (checkWin(currentPlayer))
            {
                displayBoard();
                cout << "Player " << currentPlayer << " wins!" << endl;
                score.addWin(currentPlayer);
                score.save();
                break;
            }

            if (!isMovesLeft())
            {
                displayBoard();
                cout << "Match Draw!" << endl;
                score.addDraw();
                score.save();
                break;
            }

            switchPlayer();
        }
    }

    void playVsAI()
    {
        resetBoard();
        currentPlayer = 'X';

        while (true)
        {
            displayBoard();

            if (currentPlayer == 'X')
            {
                cout << "Enter row and column (1-3) or 0 0 to save: ";
                int r, c;
                cin >> r >> c;

                if (r == 0 && c == 0)
                {
                    saveGame();
                    cout << "Game Saved" << endl;
                    break;
                }

                if (!makeMove(r, c))
                {
                    cout << "Invalid move" << endl;
                    continue;
                }

                if (checkWin('X'))
                {
                    displayBoard();
                    cout << "You win!" << endl;
                    score.addWin('X');
                    score.save();
                    break;
                }

                switchPlayer();
            }
            else
            {
                simpleAI();

                if (checkWin('O'))
                {
                    displayBoard();
                    cout << "AI wins!" << endl;
                    score.addWin('O');
                    score.save();
                    break;
                }

                switchPlayer();
            }

            if (!isMovesLeft())
            {
                displayBoard();
                cout << "Match Draw!" << endl;
                score.addDraw();
                score.save();
                break;
            }
        }
    }

    void resumeGame()
    {
        if (!loadGame())
        {
            cout << "No saved game found" << endl;
            return;
        }

        cout << "Game Loaded" << endl;

        while (true)
        {
            displayBoard();
            cout << "Player " << currentPlayer << " enter row and column (1-3): ";
            int r, c;
            cin >> r >> c;

            if (!makeMove(r, c))
            {
                cout << "Invalid move" << endl;
                continue;
            }

            if (checkWin(currentPlayer))
            {
                displayBoard();
                cout << "Player " << currentPlayer << " wins!" << endl;
                score.addWin(currentPlayer);
                score.save();
                break;
            }

            if (!isMovesLeft())
            {
                displayBoard();
                cout << "Match Draw!" << endl;
                score.addDraw();
                score.save();
                break;
            }

            switchPlayer();
        }
    }

    void showScore()
    {
        score.show();
    }
};

int main()
{
    TicTacToe game;
    int choice;

    do
    {
        cout << "===== TIC TAC TOE =====" << endl;
        cout << "1. 1 vs 1" << endl;
        cout << "2. 1 vs AI" << endl;
        cout << "3. Resume Saved Game" << endl;
        cout << "4. Show Scoreboard" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            game.play1v1();
            break;

        case 2:
            game.playVsAI();
            break;

        case 3:
            game.resumeGame();
            break;

        case 4:
            game.showScore();
            break;

        case 5:
            cout << "Exiting..." << endl;
            break;

        default:
            cout << "Invalid choice" << endl;
        }

    } while (choice != 5);

    return 0;
}