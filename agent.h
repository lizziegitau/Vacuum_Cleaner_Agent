#ifndef AGENT__
#define AGENT__

#include <string>
#include <vector>

using std::string;
using std::vector;

// -----------------------------------------------------------
//              class Agent
// -----------------------------------------------------------
class Environment;
class Agent
{
public:
	Agent();

	enum ActionType
	{
		actUP,
		actDOWN,
		actLEFT,
		actRIGHT,
		actSUCK,
		actIDLE
	};

	void Perceive(const Environment &env);
	ActionType Think();

private:
	static const int SIZE = 10;
	enum CellState
	{
		Unknown = 0,
		Free = 1,
		Wall = 2
	};

	int x, y;
	bool bump_, dirty_;
	ActionType lastAction;

	CellState maze[SIZE][SIZE];
	int visits[SIZE][SIZE];

	void updateModel();
	bool inside(int a, int b) const { return a >= 0 && a < SIZE && b >= 0 && b < SIZE; }
	ActionType exploreDirection();
	static void actionDelta(ActionType a, int &dx, int &dy);
};

string ActionStr(Agent::ActionType);

#endif
