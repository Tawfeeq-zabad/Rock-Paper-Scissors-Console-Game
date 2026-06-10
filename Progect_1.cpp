#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

enum enGameChoice { Stone = 1, Paper = 2, Scissors = 3 };
enum enWinner { Player1 = 1, Computer = 2, Draw };

struct stRoundInfo
{
	short RoundNumber = 0;
	enGameChoice Player1Choice;
	enGameChoice ComputerChoice;
	enWinner Winner;
	string WinnerName;
};

struct stGameResults
{
	short GameRounds = 0;
	short Player1WinTimes = 0;
	short Computer2WinTimes = 0;
	short DrawTimes = 0;
	enWinner GameWinner;
	string WinnerName = "";
};

int RandomNumber(int From, int To)
{

	//Function to generate a random number
	int random = rand() % (To - From + 1) + From;
	return random;

}

string WinnerName(enWinner Winner)
{

	string arrWinner[3] = { "Player1", "Computer", "Nor Winner" };
	return arrWinner[Winner - 1];

}

enWinner WhoWonTheRound(stRoundInfo RoundInfo)
{

	if (RoundInfo.Player1Choice == RoundInfo.ComputerChoice)
		return enWinner::Draw;



	switch (RoundInfo.Player1Choice)
	{
	case enGameChoice::Stone:
		if (RoundInfo.ComputerChoice == enGameChoice::Paper)
			return enWinner::Computer;
		break;
	case enGameChoice::Paper:
		if (RoundInfo.ComputerChoice == enGameChoice::Scissors)
			return enWinner::Computer;
		break;
	case enGameChoice::Scissors:
		if (RoundInfo.ComputerChoice == enGameChoice::Stone)
			return enWinner::Computer;
		break;
	}



	return enWinner::Player1;

}

string ChoiceName(enGameChoice Choice)
{

	string arrGameChoice[3] = { "Stone", "Paper", "Scissors" };
	return arrGameChoice[Choice - 1];

}

void SetWinnerScreenColor(enWinner Winner)
{

	switch (Winner)
	{
	case enWinner::Player1:
		system("color 2F");
		break;
	case enWinner::Computer:
		system("color 4F");
		cout << "\a";
		break;
	case enWinner::Draw:
		system("color 6F");
		break;
	}

}

void PrintRoundResults(stRoundInfo RoundInfo)
{

	cout << "\n__________Round [" << RoundInfo.RoundNumber << "] _____\n\n";
	cout << "Player1  Choice: " << ChoiceName(RoundInfo.Player1Choice) << endl;
	cout << "Computer Choice: " << ChoiceName(RoundInfo.ComputerChoice) << endl;
	cout << "Round Winner   : [" << RoundInfo.WinnerName << "] \n";
	cout << "____________________________________________\n" << endl;

	SetWinnerScreenColor(RoundInfo.Winner);

}

enWinner WhoWonTheGame(short PlayerWinTime, short ComputerWinTime)
{

	if (PlayerWinTime > ComputerWinTime)
		return enWinner::Player1;
	else if (ComputerWinTime > PlayerWinTime)
		return enWinner::Computer;
	else
		return enWinner::Draw;

}

stGameResults FillGameResults(int GameRounds, short Player1WinTimes, short ComputerWinTimes, short DrawTimes)
{

	stGameResults GameResults;

	GameResults.GameRounds = GameRounds;
	GameResults.Player1WinTimes = Player1WinTimes;
	GameResults.Computer2WinTimes = ComputerWinTimes;
	GameResults.DrawTimes = DrawTimes;
	GameResults.GameWinner = WhoWonTheGame(Player1WinTimes, ComputerWinTimes);
	GameResults.WinnerName = WinnerName(GameResults.GameWinner);

	return GameResults;

}

enGameChoice GetComputerChoice()
{

	return (enGameChoice)RandomNumber(1, 3);

}

enGameChoice ReadPlayer1Choice()
{

	short Choice;

	do
	{
		cout << "\nYour Choice: [1]:Stone, [2]:Paper, [3]:Scissors ? ";
		cin >> Choice;

	} while (Choice < 1 || Choice > 3);

	return (enGameChoice)Choice;

}

stGameResults PlayGame(short HowManyRounds)
{
	stRoundInfo RoundInfo;
	short Player1Times = 0, ComputerTimes = 0, DrawTimes = 0;

	for (short GameRound = 1; GameRound <= HowManyRounds; GameRound++)
	{
		cout << "\nRound [" << GameRound << "] begins:\n";

		RoundInfo.RoundNumber = GameRound;
		RoundInfo.Player1Choice = ReadPlayer1Choice();
		RoundInfo.ComputerChoice = GetComputerChoice();
		RoundInfo.Winner = WhoWonTheRound(RoundInfo);
		RoundInfo.WinnerName = WinnerName(RoundInfo.Winner);


		//Increase win/Draw counters
		if (RoundInfo.Winner == enWinner::Player1)
			Player1Times++;
		else if (RoundInfo.Winner == enWinner::Computer)
			ComputerTimes++;
		else
			DrawTimes++;


		PrintRoundResults(RoundInfo);

	}

	return FillGameResults(HowManyRounds, Player1Times, ComputerTimes, DrawTimes);

}

short ReadHowManyRounds()
{
	int GameRounds = 1;

	do
	{
		cout << "How Many Rounds 1 to 10 ? \n";
		cin >> GameRounds;

	} while (GameRounds < 1 || GameRounds > 10);

	return GameRounds;

}

string Tabs(short NumberOfTabs)
{

	string t = "";
	for (int i = 0; i < NumberOfTabs; i++)
	{
		t = t + "\t";
	}

	return t;

}

void ShowGameOverScreen()
{

	cout << Tabs(2) << "_________________________________________________________\n\n";
	cout << Tabs(2) << "              +++ G a m e  O v e r +++\n";
	cout << Tabs(2) << "_________________________________________________________\n\n";

}

void ShowFinalGameResults(stGameResults GameResults)
{
	
	cout << Tabs(2) << "_____________________ [Game Results ]_____________________\n\n";
	cout << Tabs(2) << "Game Rounds        : " << GameResults.GameRounds << endl;
	cout << Tabs(2) << "Player1 won times  : " << GameResults.Player1WinTimes << endl;
	cout << Tabs(2) << "Computer won times : " << GameResults.Computer2WinTimes << endl;
	cout << Tabs(2) << "Draw times         : " << GameResults.DrawTimes << endl;
	cout << Tabs(2) << "Final Winner       : " << WinnerName(GameResults.GameWinner) << endl;
	cout << Tabs(2) << "_____________________________________________________________\n\n";

	SetWinnerScreenColor(GameResults.GameWinner);

}

void ResetScreen()
{

	system("cls");
	system("color 0F");

}

void StartGame()
{

	char PlayAgain = 'Y';

	do
	{
		ResetScreen();
		stGameResults GameResults = PlayGame(ReadHowManyRounds());
		ShowGameOverScreen();
		ShowFinalGameResults(GameResults);

		cout << endl << Tabs(3) << "Do you want to play again? Y/N? ";
		cin >> PlayAgain;

	} while (PlayAgain == 'Y' || PlayAgain == 'y');


}

int main()
{
	//Seeds the random number generator in C++, called only once
	srand((unsigned)time(NULL));


	StartGame();

	return 0;

}