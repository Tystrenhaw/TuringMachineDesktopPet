#include "Rules.h"
#include <vector>
#include<fstream>
action::action(std::string shift , int mov, int write ) {
	shiftTo = shift;
	if (mov < 0)
		move = -1;
	else if (mov > 1)
		move = 1;
	else
		move = 0;
	toWrite = static_cast<bool>(write);
}
std::string action::toString() {
	std::string result;
	std::string w = toWrite ? "1" : "0";
	std::string m;
	if (move == -1)
		m = "左移";
	else if (move == 1)
		m = "右移";
	else
		m = "不移";
	if (shiftTo == "Halt")
		result = "**停机**";
	else
		result = ("写" + w + "，" + m + "，移态" + shiftTo);
	return result;
}
Rules::Rules(std::vector<std::string> state_names, std::vector<action> a0, std::vector<action> a1,int p) {
	stateNames = state_names;
	actions_0 = a0;
	actions_1 = a1;
	pos = p;
}
action Rules::getAction(bool state) {
	action result;
	if (pos < 0)
		return result;
	if (state)
		result = actions_1[pos];
	else
		result = actions_0[pos];
	pos = find(result.shiftTo);
	return result;
}
void Rules::setPos(int p) {
	if (p < 0 || p >= actions_0.size())
		throw "Error: Initial state position is not reasonable\n";
	pos = p;
}
int Rules::find(std::string stateName) {
	if (stateName == "Halt") {
		return -100;
	}
	for (int i = 0; i < stateNames.size(); i++) {
		if (stateNames[i] == stateName)
			return i;
	}
	throw "Error:Unknown state name \" " + stateName + " \"\n";
}
void Rules::rulesOutput() {
	std::ofstream o;
	o.open("rules_table.md");
	o << "| 状态 | 读取到 0 | 读取到 1 |\n";
	o << "| :---: | :---: | :---: |\n";
	for (int i = 0; i < stateNames.size(); i++) {
		o << "| " << stateNames[i] << " | " << actions_0[i].toString()
		  << " | " << actions_1[i].toString() << " |\n";
	}
}