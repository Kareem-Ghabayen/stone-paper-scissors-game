#include <iostream>
using namespace std;
int RreadNumber(string statment) {
	cout << statment << "\n";
	int number;
	do {
		cin >> number;
	} while (number < 0);
	return number;
}

int RandomNumber(int from, int to) {
	return (rand() % (to - from + 1) + from);
}
enum YesOrNo { Yes = 1, No = 2 };
YesOrNo FillYesOrNo(char type) {
	if (type == 'y' || type == 'Y')
		return YesOrNo::Yes;
	else if (type == 'n' || type == 'N')
		return YesOrNo::No;

}
enum TypeOfGame { stone = 1, paper = 2, scissor = 3 };
TypeOfGame fillTypeGame(int number) {
	return (TypeOfGame)number;
}
enum GameResult { won = 1, lose = 2, draw = 3 };
int ManyOfGame() {
	return RreadNumber(" how many game you want to play 1 - 10 \n");

}
string printTheChoice(TypeOfGame choice) {
	switch (choice) {
	case 1:return "stone"; break;
	case 2:  return"paper"; break;
	case 3: return "scissor"; break;
	}
}
struct stRoundInfo {
	int numberOfRound;
	TypeOfGame playerChoice;
	TypeOfGame ComputerChoice;
	GameResult resultOfRound;
	string nameOfWinner;
};
struct stGameInfo {
	stRoundInfo getRoundInfo;
	int CountOfWon;
	int CountOfdraw;
	int CountOfLose;
	string NameOfGameWinner;
};

TypeOfGame computerChoice() {

	return TypeOfGame(RandomNumber(1, 3));
}
TypeOfGame PlayerChoice() {
	int number;
	do {
		cout << "your choic : [1] :stone , [2]: baber , [3] : scissor ?";

		cin >> number;
	} while (number > 3 && number < 1);

	return TypeOfGame(number);
}
GameResult fillRoundResult(TypeOfGame computer, TypeOfGame player) {
	if ((int(computer)) == (int(player)))
		return GameResult::draw;
	switch (computer) {
	case 1:
		if (int(player) == 2)
			return  GameResult::won;
		else 	return  GameResult::lose;
	case 2:

		if (int(player) == 1) return  GameResult::lose;
		else 	return  GameResult::won;
	case 3:
		if (int(player) == 1)
			return  GameResult::won;
		else 	return  GameResult::lose;
	}

}
string WinnerName(GameResult Winner)
{
	string arrWinnerName[3] = { "Player1", "Computer", "No Winner (Draw)" };
	return arrWinnerName[Winner - 1];
}
GameResult fillGameResult(int playerWon, int computerwon) {
	if (playerWon > computerwon)
		return GameResult::won;
	else if (playerWon < computerwon)
		return GameResult::lose;
	else
		return GameResult::draw;

}

stRoundInfo FillRoundInfo() {
	stRoundInfo Round;
	Round.numberOfRound = ManyOfGame();
	Round.playerChoice = PlayerChoice();
	Round.ComputerChoice = computerChoice();
	Round.resultOfRound = fillRoundResult(Round.ComputerChoice, Round.playerChoice);
	Round.nameOfWinner = WinnerName(Round.resultOfRound);
	return Round;
}
string NameOfGameWinner(int numberOfWone, int numberOfLose) {
	if (numberOfWone == numberOfLose)
		return WinnerName(GameResult::draw);
	else if (numberOfWone > numberOfLose)
		return WinnerName(GameResult::won);
	else
		return WinnerName(GameResult::lose);

}

void printGameResultOnScreen(GameResult result) {
	switch (result) {
	case 1:
		system("color 2f");
		break;
	case 2:
		system("color 4f");
		cout << '\a';
		break;
	case 3:
		system("color 6f");
		break;

	}
}


void printRoundInfo(stRoundInfo RoundInfo)
{
	cout << "\n____________ Round [" << RoundInfo.numberOfRound << "] ____________\n\n";
	cout << "Player1 Choice: " << printTheChoice(RoundInfo.playerChoice) << endl;
	cout << "Computer Choice: " << printTheChoice(RoundInfo.ComputerChoice) << endl;
	cout << "Round Winner   : [" << RoundInfo.nameOfWinner << "]\n";
	printGameResultOnScreen(RoundInfo.resultOfRound);
	cout << "_________________________________________\n" << endl;
}

stGameInfo playRound(int numberOfRound) {
	stGameInfo game;
	stRoundInfo Round;
	int numberOFWon = 0, numberOFLos = 0, numberOFDraw = 0;
	for (int i = 0; i < numberOfRound; i++) {
		Round.numberOfRound = i + 1;
		Round.playerChoice = PlayerChoice();
		Round.ComputerChoice = computerChoice();
		Round.resultOfRound = fillRoundResult(Round.ComputerChoice, Round.playerChoice);
		Round.nameOfWinner = WinnerName(Round.resultOfRound);
		if (Round.resultOfRound == GameResult::won)
			numberOFWon++;
		else if (Round.resultOfRound == GameResult::lose)
			numberOFLos++;
		else numberOFDraw++;
		printRoundInfo(Round);
	}
	game.CountOfdraw = numberOFDraw;
	game.CountOfLose = numberOFLos;
	game.CountOfWon = numberOFWon;
	game.NameOfGameWinner = NameOfGameWinner(numberOFWon, numberOFLos);
	game.getRoundInfo = Round;
	return game;
}
void StartGame()
{
	char PlayAgain = 'Y';
	do
	{
		system("cls");
		stGameInfo GameResults = playRound(ManyOfGame());
		cout << "\nGame Over! Winner: " << GameResults.NameOfGameWinner << endl;
		cout << "\nDo you want to play again? (Y/N): ";
		cin >> PlayAgain;
	} while (FillYesOrNo(PlayAgain) == YesOrNo::Yes);
}
void startGame() {
	StartGame();

}





int main()
{
	startGame();
}