#include "agent.h"
#include "environment.h"

// -----------------------------------------------------------
Agent::Agent()
	: bump_(false), dirty_(false), x(SIZE / 2), y(SIZE / 2), lastAction(actIDLE)
{
	for (int i = 0; i < SIZE; i++)
	{
		for (int j = 0; j < SIZE; j++)
		{
			maze[i][j] = Unknown;
			visits[i][j] = 0;
		}
	}
}

// -----------------------------------------------------------
void Agent::Perceive(const Environment &env)
{
	bump_ = env.isJustBump();
	dirty_ = env.isCurrentPosDirty();
	updateModel();
}

// -----------------------------------------------------------
void Agent::updateModel()
{
	int dx = 0, dy = 0;
	actionDelta(lastAction, dx, dy);

	if (lastAction >= actUP && lastAction <= actRIGHT)
	{
		if (bump_)
		{
			int wx = x + dx;
			int wy = y + dy;
			if (inside(wx, wy))
				maze[wx][wy] = Wall;
		}
		else
		{
			x += dx;
			y += dy;
		}
	}

	if (inside(x, y))
	{
		maze[x][y] = Free;
		visits[x][y]++;
	}
}

// -----------------------------------------------------------
Agent::ActionType Agent::Think()
{
	if (dirty_)
	{
		lastAction = actSUCK;
		return actSUCK;
	}

	ActionType move = exploreDirection();
	lastAction = move;
	return move;
}

// -----------------------------------------------------------
Agent::ActionType Agent::exploreDirection()
{
	struct Move
	{
		ActionType a;
		int nx, ny;
	} moves[4] = {
		{actUP, x - 1, y},
		{actDOWN, x + 1, y},
		{actLEFT, x, y - 1},
		{actRIGHT, x, y + 1}};

	for (int i = 0; i < 4; i++)
	{
		if (inside(moves[i].nx, moves[i].ny) && maze[moves[i].nx][moves[i].ny] == Unknown)
			return moves[i].a;
	}

	int best = -1;
	int bestCount = 1e9;
	for (int i = 0; i < 4; i++)
	{
		if (inside(moves[i].nx, moves[i].ny) && maze[moves[i].nx][moves[i].ny] == Free)
		{
			if (visits[moves[i].nx][moves[i].ny] < bestCount)
			{
				bestCount = visits[moves[i].nx][moves[i].ny];
				best = i;
			}
		}
	}

	if (best != -1)
		return moves[best].a;

	return actIDLE;
}

// -----------------------------------------------------------
void Agent::actionDelta(ActionType a, int &dx, int &dy)
{
	dx = dy = 0;
	switch (a)
	{
	case actUP:
		dx = -1;
		break;
	case actDOWN:
		dx = 1;
		break;
	case actLEFT:
		dy = -1;
		break;
	case actRIGHT:
		dy = 1;
		break;
	default:
		break;
	}
}

// -----------------------------------------------------------
string ActionStr(Agent::ActionType action)
{
	switch (action)
	{
	case Agent::actUP:
		return "UP";
	case Agent::actDOWN:
		return "DOWN";
	case Agent::actLEFT:
		return "LEFT";
	case Agent::actRIGHT:
		return "RIGHT";
	case Agent::actSUCK:
		return "SUCK";
	case Agent::actIDLE:
		return "IDLE";
	default:
		return "???";
	}
}
