#pragma once
#include "Rules.h"
class TuringMachine
{
private:
	bool* sequence;
	int sleep;
	int length;
	int current;
	int leftFarthest;
	int rightFarthest;
	int stepCount;
	Rules rule;
public:
	TuringMachine(Rules& rul);
	~TuringMachine();
	void setRule(Rules& rul);
	void setSeq(bool* seq,int leng,int startPos);
	void setSleep(int t);
	void print();
	void start();
	void extend(std::string direction,bool fillings=false);
	void outputRules();
};

