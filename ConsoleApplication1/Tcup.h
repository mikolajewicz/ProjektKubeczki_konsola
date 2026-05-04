#pragma once
#include <iostream>
#include <vector>

#include "Tsubstance.h"

class Tcup
{
	std::vector<Tsubstance> substances;
	std::vector<double> volumes;

public:
	void add(Tsubstance substance, double volume_in_ml);
	void add(std::string name, double volume_in_ml);
	void show();
	void print_coe_mass();
	void print_coe_vol();
	void define_vol_percentage(Tsubstance substance, double volume_in_ml);
	void define_vol_percentage(std::string name, double volume_in_ml);
	void przelej(Tcup& cup, double volume_in_ml);
	void subtract(int indeks, double vol_coe);

	void define_mass_percentage(Tsubstance substance, double volume_in_ml);
	void define_mass_percentage(std::string name, double volume_in_ml);

private:
		int get_substance_id(std::string name);

};
