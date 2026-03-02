#include "TuringMachine.h"
#include <iostream>
#include <thread>
#include <chrono>
TuringMachine::TuringMachine(Rules& rul):rule(rul){
	sleep = 200;
	length = 20;
	sequence = new bool[20];
	for (int i = 0; i < 20; i++)
		sequence[i] = false;
	current = 10;
	leftFarthest = 10;
	rightFarthest = 10;
	stepCount = 0;
}
TuringMachine::~TuringMachine() {
	delete[] sequence;
}
void TuringMachine::setRule(Rules& rul) {
	rule = rul;
}
void TuringMachine::setSeq(bool* seq,int leng,int startpPos) {
	delete[] sequence;
	sequence = seq;
	length = leng;
	current = startpPos;
}
void TuringMachine::setSleep(int t) {
	sleep = t;
}
void TuringMachine::print() {
	std::cout << "...";
	for (int i = leftFarthest; i <= rightFarthest; i++) {
		if (i == current) {
			std::cout << " [";
			if (sequence[i])
				std::cout << "1] ";
			else
				std::cout << "0] ";
			continue;
		}
		if (sequence[i])
			std::cout << " 1";
		else
			std::cout << " 0";
	}
	std::cout << " ...";
}
void TuringMachine::start() {
	while(true){
		//std::cout << "current: " << current << " ";
		bool read = sequence[current];
		action a = rule.getAction(read);
		stepCount += 1;
		sequence[current] = a.toWrite;
		current += a.move;
		std::string nextState = a.shiftTo;
		if (current < leftFarthest)
		{
			leftFarthest -= 1;
			if(leftFarthest<0)
				extend("left");
		}
		if (current > rightFarthest)
		{
			rightFarthest += 1;
			if(rightFarthest>=length)
				extend("right");
		}
		print();
		if (nextState == "Halt") {
			std::cout << "\n |> Halted after "<<stepCount<<" steps";
			break;
		}
		std::cout << '\r';
		if(sleep>5)
			std::this_thread::sleep_for(std::chrono::milliseconds(sleep));
	}
	
}
void TuringMachine::outputRules() {
	rule.rulesOutput();
}
void TuringMachine::extend(std::string direction,bool filling) {
	int newlen = static_cast<int>(length * 1.5);
	newlen = std::max(newlen, length + 3);
	bool* newseq = new bool[newlen];
	int offset = newlen - length;
	if (direction == "left") {
		current += offset;
		leftFarthest += offset;
		rightFarthest += offset;
		for (int i = 0; i < leftFarthest; i++) {
			newseq[i] = filling;
		}
		for (int i = leftFarthest; i <= rightFarthest; i++) {
			newseq[i] = sequence[i-offset];
		}
		for (int i = rightFarthest + 1; i < newlen; i++) {
			newseq[i] = filling;
		}
	}
	if (direction == "right") {
		for (int i = 0; i < length; i++) {
			newseq[i] = sequence[i];
		}
		for (int i = length; i < newlen; i++) {
			newseq[i] = filling;
		}
	}
	delete[] sequence;
	sequence = newseq;
	length = newlen;
}