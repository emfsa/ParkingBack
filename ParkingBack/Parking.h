#pragma once
#include <iostream>
#include <vector>
using namespace std;
struct Coordinates {
	double latitude;  // Широта
	double longitude; // Долгота
};
struct WorkingHours {
	int openHour;    
	int closeHour;   
	bool is247;      
};
class Parking
{
private:

	string _adress;
	string _parkingId;
	string _name;

	Coordinates _coordinates;
	WorkingHours _workingHours;

	bool _isClosedType;
	bool _hasElectricCharging;

	int _totalSpaces;
	int _occupiedSpaces;
	double _baseTariff;


public:
	Parking(const string& id, const string& name, const string& adress, Coordinates coords,WorkingHours hours, bool isClosed,bool hasElectric,int totalspace,double baseTariff)
	{
		_parkingId = id;
		_name = name;
		_adress = adress;
		_coordinates = coords;
		_workingHours = hours;
		_isClosedType = isClosed;
		_hasElectricCharging = hasElectric;
		_totalSpaces = totalspace;
		_baseTariff = baseTariff;
		_occupiedSpaces = 0;
	};

	const string& getId() const {
		return _parkingId;
	}
	const string& getName() const {
		return _name;
	}
	const string& getAdress() const {
		return _adress;
	}

	Coordinates getCoordinates() const {
		return _coordinates;
	}
	WorkingHours getWorkingHours() const {
		return _workingHours;
	}

	bool getIsClosedType() const {
		return _isClosedType;
	}
	bool getHasElectricCharging() const {
		return _hasElectricCharging;
	}
	int getTotalSpaces() const {
		return _totalSpaces;
	}
	int getOccupiedSpaces() const {
		return _occupiedSpaces;
	}
	int getAvailableSpaces() const {
		return _totalSpaces - _occupiedSpaces;
	}
	double getDynamicTariff() const {
		if (_totalSpaces == 0) return _baseTariff;
		double loadFactor = static_cast<double>(_occupiedSpaces) / _totalSpaces;
		if(loadFactor < 0.5) {
			return _baseTariff;
		} else if (loadFactor < 0.8) {
			return _baseTariff * 1.25;
		} else {
			return _baseTariff * 1.5;
		}
		return _baseTariff;
	}
	bool occupySpace() {
		if (getAvailableSpaces() > 0) {
			_occupiedSpaces++;
			return true;
		}
		cerr << "Parking is full. Cannot occupy space." << endl;
		return false;
	}
	void freeSpace() {
		if (_occupiedSpaces > 0) {
			_occupiedSpaces--;
		}
		else {
			cerr << "No occupied spaces to free." << endl;
		}
	}
	~Parking();


};

