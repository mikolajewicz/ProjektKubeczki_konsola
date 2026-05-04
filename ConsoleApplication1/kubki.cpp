#include <iostream>
#include <vector>
#include "Tsubstance.h"
#include "Tcup.h"
using namespace std;



int main()
{

	cout << "Hello World!\n";
	Tcup kubek1;
	kubek1.add(substancje[0], 100);

	kubek1.add(substancje[1], 50);
	kubek1.add(substancje[1], 20);

	kubek1.add("krew", 50);

	kubek1.add("wino", 50);
	kubek1.add("wino", 100);

	kubek1.show();

	kubek1.define_vol_percentage("woda", 10);
	kubek1.define_vol_percentage("krew", 50);

	kubek1.print_coe_vol();
	kubek1.print_coe_mass();
	kubek1.show();

	Tcup kubek2;
	kubek2.przelej(kubek1, 100);
	kubek1.show();
	kubek2.show();



}