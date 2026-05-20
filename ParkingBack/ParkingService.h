#pragma once
#include "ParkingDataBase.h"
#include <vector>
struct ServiceResult
{
	bool succses;
	string message;
};
class ParkingService
{
private:
	ParkingDataBase _db;
public:
	ParkingService(ParkingDataBase db) : _db(db) {};
	ServiceResult registerUser(const User& user,const string& licensePlate)
	{
		if(_db.findUserByPhone(user.getPhoneNumber()).has_value())
		{
			return { false, "Пользователь с таким номером уже существует" };
		}
		if(!_db.addUser(user))
		{
			return { false, "Ошибка при добавлении пользователя в базу данных" };
		}
		auto savedUser = _db.findUserByPhone(user.getPhoneNumber());
		if(!savedUser.has_value())
		{
			return { false, "Пользователь не найден после добавления" };
		}
		int userId = user.getUserId();
		Car newCar{ licensePlate,userId };
		if(!_db.addCar(newCar))
		{
			return { false, "Ошибка при добавлении автомобиля в базу данных" };
		}
		return { true, "Пользователь успешно зарегистрирован" };
	}
	ServiceResult registerVehicleEntry(const std::string& phoneNumber) {
		// Проверяем, есть ли такой клиент в системе
		auto userOpt = _db.findUserByPhone(phoneNumber);
		if (!userOpt.has_value()) {
			return { false, "Access denied: unauthorized user phone" };
		}

		// Ищем свободное парковочное место
		auto freeSpaces = _db.getFreeSpace();
		if (freeSpaces.empty()) {
			return { false, "Access denied: parking lot is full" };
		}

		// Выделяем клиенту первое свободное место
		int spaceId = freeSpaces[0].id;
		std::string spaceNum = freeSpaces[0].number;

		// Временный ID машины (заглушка, пока не ищем машину по userId)
		int carId = 1;

		// Открываем сессию (внутри ParkingDataBase статус места автоматом станет 'occupied')
		if (!_db.startParkingSession(carId, spaceId)) {
			return { false, "Database error while opening parking session" };
		}

		return { true, "Entry allowed. Allocated space: " + spaceNum };
	}
	ServiceResult registerVehicleExit(int sessionId,int spaceId) {
		if (!_db.closeParkingSession(sessionId, spaceId))
		{
			return { false, "Database error while closing parking session" };
		}
		return { true, "Exit allowed. Space freed." };
	}
};