#include<iostream>
#include<vector>
#include"TuringMachine.h"
#include<fstream>
int main() {
	std::vector<action> a0,a1;
	std::vector<std::string> s;
	std::ifstream i;
	i.open("rules.txt");
	//format: state_name shift0 write0 move0 shift1 write1 move1
	//"Halt" is reserved
	std::string state_name, shift0, shift1;
	int write0, write1, move0, move1;
	while (i >> state_name >> shift0 >> write0 >> move0 >> shift1 >> write1 >> move1) {
		if (state_name == "Halt")
			continue;
		s.push_back(state_name);
		action act0(shift0, move0, write0);
		action act1(shift1, move1, write1);
		a0.push_back(act0);
		a1.push_back(act1);
	}
	Rules r(s, a0, a1);
	TuringMachine t(r);
	t.outputRules();
	t.start();
	return 0;
}