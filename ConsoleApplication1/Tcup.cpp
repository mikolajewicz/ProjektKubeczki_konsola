#include "Tcup.h"
using namespace std;

void Tcup::add(Tsubstance substance, double volume_in_ml)
{
	string name = substance.get_name();
	int count = substances.size();
	bool found = false;
	int id = 0;

	for (int i = 0; i < count; i++)
	{
		if (name == substances[i].get_name())
		{
			found = true;
			//cout << "true\n";
			id = i;
		}
	}

	if (found)
	{
		volumes[id] += volume_in_ml / 1e6;
	}
	else
	{
		substances.push_back(substance);

		volumes.push_back(volume_in_ml / 1e6);
	}

}

void Tcup::add(std::string name, double volume_in_ml)
{
	int _id = get_substance_id(name);

	if(_id >= 0)
	{ 
		this->add(substancje[_id], volume_in_ml);
	}
}


int Tcup::get_substance_id(string name)
{
	int count = substancje.size();

	for (int i = 0; i < count; i++)
	{
		if (substancje[i].get_name() == name)
			return i;
	}

	cout << "Nie znaleziono plynu o nazwie \"" << name << "\"!\n";
	return -1;
}
//int Tcup::get_substance_id(string name)
//{
//	int count = substancje.size();	
//	int _id = -1;
//	bool run = true;
//
//	while (run)
//	{
//		_id += 1;
//		string sub_name = substancje[_id].get_name();
//
//		if (sub_name == name) run = false;
//		
//		if ((_id + 1 == count) and (run == true))
//		{
//			cout << "Nie znaleziono plynu o nazwie \"" << name << "\"!\n";
//			_id = -1;
//			run = false;
//		}
//	}
//	return _id;	
//}

void Tcup::show()
{
	int count = substances.size();
	for (int i = 0; i < count; i++)
	{

		double mass = substances[i].get_ro() * volumes[i] * 1000;

		cout << substances[i].get_name()
			<< "; volume: " << volumes[i] * 1e6 << "ml"
			<< "; mass: " << mass << "g"
			<< "\n";
	}
}

void Tcup::print_coe_mass()
{
	cout << "\nMass coe: ";

	int count = substances.size();
	double total_mass = 0;
	double mass;
	vector<double> mass_coes;

	for (int i = 0; i < count; i++)
	{
		mass = substances[i].get_ro() * volumes[i] * 1000;
		total_mass = total_mass + mass;
	}

	for (int i = 0; i < count; i++)
	{
		mass = substances[i].get_ro() * volumes[i] * 1000;
		mass_coes.push_back(mass / total_mass);
		cout << mass_coes[i] << " - ";
	}
}

void Tcup::print_coe_vol()
{
	cout << "\nVolume coe: ";

	int count = substances.size();
	double total_volume = 0;
	vector<double> vol_coes;

	for (int i = 0; i < count; i++)
	{
		total_volume = total_volume + volumes[i];
	}

	for (int i = 0; i < count; i++)
	{
		vol_coes.push_back(volumes[i] / total_volume);
		cout << vol_coes[i] << " - ";
	}

}


void Tcup::define_vol_percentage(Tsubstance substance, double volume_percentage)
{
	int count = substances.size();
	double total_volume = 0;
	string name = substance.get_name();
	bool found = false;
	int id = 0;

	for (int i = 0; i < count; i++)
	{
		total_volume = total_volume + volumes[i];
		if (name == substances[i].get_name())
		{
			found = true;
			id = i;
		}
	}

	if (found)
	{
		double already_in_vol = volumes[id];
		double already_in_percentage = already_in_vol / total_volume * 100;
		double diffrence = volume_percentage - already_in_percentage;
		
		if (diffrence >= 0) 
		{
			double a = already_in_vol;
			double v = total_volume;
			double p = volume_percentage / 100;

			double add_volume = (p * v - a) / (1.0 - p) * 1e6;
			
			cout << "\naby uzyskac " << volume_percentage << "% objetosci\ntrzeba dodac " << add_volume << "ml " << name << "\n" << endl;
			this->add(name, add_volume);

		}
		else 
		{
			cout << "\njuz jest wiecej niz zadano\n";
		}
	}

	else
	{
		double add_volume = volume_percentage / 100 * total_volume / (1 - volume_percentage / 100) * 1e6;
		cout << "\naby uzyskac " << volume_percentage << "% objetosci\ntrzeba dodac " << add_volume << "ml " << name << "\n" << endl;
		this->add(name, add_volume);
	}
}


void Tcup::define_vol_percentage(std::string name, double volume_percentage)
{
	int _id = get_substance_id(name);

	if (_id >= 0)
	{
		this->define_vol_percentage(substancje[_id], volume_percentage);
	}
}



void Tcup::define_mass_percentage(Tsubstance substance, double mass_percentage)
{
	int count = substances.size();
	double total_mass = 0;
	string name = substance.get_name();
	bool found = false;
	int id = 0;

	for (int i = 0; i < count; i++)
	{
		total_mass += substances[i].get_ro() * volumes[i];
		if (name == substances[i].get_name())
		{
			found = true;
			id = i;
		}
	}

	if (found)
	{
		double already_in_mass = volumes[id] * substances[id].get_ro();
		double already_in_percentage = already_in_mass / total_mass * 100;
		double diffrence = mass_percentage - already_in_percentage;

		if (diffrence >= 0)
		{
			double a = already_in_mass;
			double v = total_mass;
			double p = mass_percentage / 100;

			double add_mass = (p * v - a) / (1.0 - p) * 1e6;

			double add_volume = add_mass / substances[id].get_ro();

			cout << "\naby uzyskac " << mass_percentage << "% masy\ntrzeba dodac " << add_volume << "ml " << name << "\n" << endl;
			this->add(name, add_volume);

		}
		else
		{
			cout << "\njuz jest wiecej niz zadano\n";
		}
	}

	else
	{
		double add_mass = mass_percentage / 100 * total_mass / (1 - mass_percentage / 100) * 1e6;
		double add_volume = add_mass / substances[id].get_ro();

		cout << "\naby uzyskac " << mass_percentage << "% masy\ntrzeba dodac " << add_volume << "ml " << name << "\n" << endl;
		this->add(name, add_volume);
	}
}

void Tcup::define_mass_percentage(std::string name, double mass_percentage)
{
	int _id = get_substance_id(name);

	if (_id >= 0)
	{
		this->define_mass_percentage(substancje[_id], mass_percentage);
	}
}

void Tcup::przelej(Tcup& cup, double volume_in_ml) 
{
	int count = cup.substances.size();
	double total_volume = 0;

	for (int i = 0; i < count; i++)
	{
		total_volume = total_volume + cup.volumes[i];
	}

	double vol_coe = volume_in_ml / (total_volume * 1e6);
	//
	//cout << total_volume << "\n";
	//cout << vol_coe;

	for (int i = 0; i < count; i++)
	{
		this->add(cup.substances[i], cup.volumes[i] * 1e6 * vol_coe);
		cup.subtract(i, vol_coe);
	}
}

void Tcup::subtract(int indeks, double vol_coe) 
{
	volumes[indeks] -= volumes[indeks] * vol_coe;
}