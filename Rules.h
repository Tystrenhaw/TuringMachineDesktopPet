#pragma once
#include<string>
#include<vector>
struct action
{
	std::string shiftTo;
	int move;
	bool toWrite;
	action(std::string shift="", int mov=0, int write=0);
	std::string toString();
};

class Rules
{
private:
	std::vector<std::string> stateNames;
	std::vector<action> actions_0;
	std::vector<action> actions_1;
	int pos;
public:
	Rules(std::vector<std::string> state_names, std::vector<action> a0, std::vector<action> a1,int p=0);
	action getAction(bool state);
	void setPos(int p);
	int find(std::string stateName);
	void rulesOutput();
};

