#include "Tsubstance.h"
#include <vector>
using namespace std;

Tsubstance::Tsubstance(string name, double ro)
{
	this->name = name;
	this->ro = ro;
}

string Tsubstance::get_name()
{
	return name;
}

double Tsubstance::get_ro()
{
	return ro;
}

vector<Tsubstance> substancje =
{
	Tsubstance{"woda", 997.8},
	Tsubstance{"mleko", 1030},
	Tsubstance{"oliwa", 920},
	Tsubstance{"krew", 1050},
	Tsubstance{"wino", 1000}
};