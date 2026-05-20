#pragma once
#include <iostream>
#include <vector>
#include <chrono>
using namespace std;

class User
{
private:
	string _phoneNumber;
	string _name;
	vector<string> _carNumbers;
	string _cardNumber;
	unsigned int _userId;
	string _activeCar;
	bool _isParked = false;
	string _currentParkingId;
	string _reservedParkingId;
	chrono::time_point<chrono::system_clock> _parkingStartTime;
public:
	User(const string& phoneNumber, const string& name, const vector<string>& carNumber, const string& cardNumber) {
		_phoneNumber = phoneNumber;
		_name = name;
		_carNumbers = carNumber;
		_cardNumber = cardNumber;
		if (!_carNumbers.empty())
		{
			_activeCar = _carNumbers[0];
		}
	};

	const string& getPhoneNumber() const {
		return _phoneNumber;
	}
	const string& getName() const {
		return _name;
	}
	const vector<string>& getCarNumber() const{
		return _carNumbers;
	}
	const string& getCardNumber() const{
		return _cardNumber;
	}
	const unsigned int getUserId() const {
		return _userId;
	}
	
	const string& getActiveCar() const
	{
		return _activeCar;
	}

	bool getIsParked() const
	{
		return _isParked;
	}
	bool setActiveCar(size_t carIndex)
	{
		if (carIndex < _carNumbers.size())
		{
			_activeCar = _carNumbers[carIndex];
			return true;
		}
		else
		{
			return false;
		}
	}

	void startParking(const string& parkingID)
	{
		if (!_activeCar.empty())
		{
			_isParked = true;
			_currentParkingId = parkingID;
			_parkingStartTime = chrono::system_clock::now();
		}
		else
		{
			cerr << "No active car selected. Cannot start parking." << endl;
		}
	}

	long long endParking()
	{
		if (_isParked)
		{
			_isParked = false;
			auto parkingEndTime = chrono::system_clock::now();
			auto duration = chrono::duration_cast<chrono::minutes>(parkingEndTime - _parkingStartTime).count();
			_currentParkingId = "";
			return duration;
		}
		else
		{
			cerr << "No active parking session. Cannot end parking." << endl;
			return 0;
		}
	}

	const string& getCurrentParkingId() const
	{
		return _currentParkingId;
	}
	
	void reserveParking(const string& parkingID)
	{
		_reservedParkingId = parkingID;
	}
	void cancelReservation()
	{
		_reservedParkingId = "";
	}
	const string& getReservedParkingId() const
	{
		return _reservedParkingId;
	}
};