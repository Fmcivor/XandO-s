#include <iostream>

using namespace std;

//global variables
static char mainBoard[3][3] = {
		{'1','2','3'},
		{'4','5','6'},
		{'7','8','9'} };

static bool player1 = true;

static int rowsPlayer1[] = { 0,0,0 };
static int colsPlayer1[] = { 0,0,0 };
static int leftToRightDiagPlayer1 = 0;
static int rightToLeftDiagPlayer1 = 0;

static int rowsPlayer2[] = { 0,0,0 };
static int colsPlayer2[] = { 0,0,0 };
static int leftToRightDiagPlayer2 = 0;
static int rightToLeftDiagPlayer2 = 0;

void displayBoard(char board[3][3]) {

	for (int y = 0; y < 3; y++)
	{
		cout << "\n";
		for (int x = 0; x < 3; x++)
		{
			cout << board[y][x];
			if (x != 2)
			{
				cout << "|";
			}
		}
	}
	cout << "\n";
}

bool updateBoard(int position) {
	char player = 'O';
	if (player1)
	{
		player = 'X';
	}
	
	int row = (position-1) / 3;
	int col = (position - 1) % 3;

	mainBoard[row][col] = player;

	if (player1)
	{
		rowsPlayer1[row] += 1;
		colsPlayer1[col] += 1;

		if (row == col)
		{
			leftToRightDiagPlayer1++;
		}
		if (row+col == 2)
		{
			rightToLeftDiagPlayer1++;
		}

		if (rowsPlayer1[row] == 3 || colsPlayer1[col] == 3 || leftToRightDiagPlayer1 ==3 || rightToLeftDiagPlayer1==3)
		{
			return true;
		}
	}
	else {
		rowsPlayer2[row] += 1;
		colsPlayer2[col] += 1;

		if (row == col)
		{
			leftToRightDiagPlayer2++;
		}
		if (row + col == 2)
		{
			rightToLeftDiagPlayer2++;
		}

		if (rowsPlayer2[row] == 3 || colsPlayer2[col] == 3 || leftToRightDiagPlayer2 == 3 || leftToRightDiagPlayer2 == 3)
		{
			return true;
		}
	}

	return false;
}






int main() {

	bool win = false;
	

	int remainingPositions[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };


	cout << "Player 1 will use x's and player 2 will use o's." << endl;
	cout << "choose the position you want to take by entering the associated number." << "\n" << endl;

	int numberOfTurns = 0;
	do
	{

		if (numberOfTurns == 9)
		{
			break;
		}

		
		displayBoard(mainBoard);
		cout << "\n";
		int choice = 0;
		bool validChoice = false;
		do
		{
			if (player1)
			{
				cout << "Player 1 choose a position:";
			}
			else {
				cout << "PLayer 2 choose a position:";
			}
			

			cin >> choice;

			for (int i = 0; i < 9; i++)
			{
				if (choice == remainingPositions[i] && choice != 0)
				{
					validChoice = true;
					remainingPositions[i] = 0;
					numberOfTurns++;
					break;
				}
			}

			if (validChoice == false)
			{
				cout << "invalid position try again." << endl;
			}
		} while (validChoice == false);
		

		win = updateBoard(choice);

	
		if (win == true && player1)
		{
			displayBoard(mainBoard);
			cout << "Player 1 has won";
		}
		else if (win == true && player1 == false)
		{
			displayBoard(mainBoard);
			cout << "Player 2 has won";
		}

		player1 = !player1;


	} while (win == false);


	if (win == false)
	{
		cout << "Nobody won";
	}
	return 0;

}
