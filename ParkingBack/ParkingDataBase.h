#pragma once
#include <pqxx/pqxx>
#include <vector>
#include <string>
#include <iostream>
#include "User.h"
#include "Parking.h"
using namespace std;
struct Car
{
	string licensePlate;
	int userId;
};
struct ParkingSpace
{
	int id;
	string number;
	string status;
	double pricePerHour;
};
struct ParkingSession
{
	int id;
	int carId;
	int parkingSpaceId;
	string startTime;
	optional<string> endTime;
};


class ParkingDataBase
{
private:
	std::string _connectionString; 

public:
	ParkingDataBase(const std::string& connStr) : _connectionString(connStr) {}

	bool addUser(const User& user) {
		try {
			
			pqxx::connection c(_connectionString);
			pqxx::work w(c);

			w.exec_params(
				"INSERT INTO users (phone_number, name, card_number) VALUES ($1, $2, $3);",
				user.getPhoneNumber(), user.getName(), user.getCardNumber()
			);

			w.commit();
			return true;
		}
		catch (const std::exception& e) {
			std::cerr << "Ошибка БД: " << e.what() << std::endl;
			return false;
		}
	}

	optional<User> findUserByPhone(const std::string& phoneNumber) {
		try {
			pqxx::connection c(_connectionString);
			pqxx::nontransaction nt(c); // Для обычного SELECT транзакция не обязательна

			pqxx::result r = nt.exec_params(
				"SELECT id, phone_number, name, card_number FROM users WHERE phone_number = $1;",
				phoneNumber
			);

			if (r.empty()) {
				return std::nullopt; // Пользователь не найден
			}

			// Собираем объект User из строки БД (подставь свой конструктор)
			auto row = r[0];
			vector<string> carNumbers;
			User user(row["phone_number"].as<std::string>(),
				row["name"].as<std::string>(),
				carNumbers,
				row["card_number"].as<std::string>());
			// Если в классе User есть поле ID, можно установить его через сеттер: user.setId(row["id"].as<int>());

			return user;
		}
		catch (const std::exception& e) {
			std::cerr << "Ошибка БД (findUserByPhone): " << e.what() << std::endl;
			return std::nullopt;
		}
	}

	bool addCar(const Car& car) {
		try {
			pqxx::connection c(_connectionString);
			pqxx::work w(c);
			w.exec_params(
				"INSERT INTO cars (license_plate, user_id) VALUES ($1, $2);",
				car.licensePlate, car.userId
			);
			w.commit();
			return true;
		}
		catch (const std::exception& e) {
			std::cerr << "Ошибка БД (addCar): " << e.what() << std::endl;
			return false;
		}
	}

	vector<ParkingSpace> getFreeSpace()
	{
		vector<ParkingSpace> freeSpaces;
		try {
			pqxx::connection c(_connectionString);
			pqxx::nontransaction nt(c);
			pqxx::result r = nt.exec("SELECT id, space_number, status, price_per_hour FROM parking_spaces WHERE status = 'free';");

			for(const auto& row : r) {
				freeSpaces.push_back({ row["id"].as<int>(), row["space_number"].as<string>(), row["status"].as<string>(), row["price_per_hour"].as<double>() });
			}
		}
		catch (const std::exception& e) {
			std::cerr << "Ошибка БД (getFreeSpace): " << e.what() << std::endl;
		}
		return freeSpaces;
	}

	bool updateSpaceStatus(int spaceId,const string& newStatus)
	{
		try{
			pqxx::connection c(_connectionString);
			pqxx::work w(c);

			w.exec_params(
				"UPDATE parking_spaces SET status = $1 WHERE id = $2;",
				newStatus, spaceId
			);
			w.commit();
			return true;
		}
		catch (const std::exception& e) {
			std::cerr << "Ошибка БД (updateSpaceStatus): " << e.what() << std::endl;
			return false;
		}
	}

	bool startParkingSession(int carId, int spaceId) {
		try {
			pqxx::connection c(_connectionString);
			pqxx::work w(c);

			// 1. Создаем запись о сессии (start_time заполняется автоматически как NOW() на стороне СУБД)
			w.exec_params(
				"INSERT INTO parking_sessions (car_id, space_id, start_time, status) VALUES ($1, $2, NOW(), 'active');",
				carId, spaceId
			);

			// 2. Сразу меняем статус места на 'occupied' (занято)
			w.exec_params(
				"UPDATE parking_spaces SET status = 'occupied' WHERE id = $1;",
				spaceId
			);

			w.commit();
			return true;
		}
		catch (const std::exception& e) {
			std::cerr << "Ошибка БД (startParkingSession): " << e.what() << std::endl;
			return false;
		}
	}

	bool closeParkingSession(int sessionId, int spaceId) {
		try {
			pqxx::connection c(_connectionString);
			pqxx::work w(c);

			// 1. Закрываем сессию, ставим время окончания
			w.exec_params(
				"UPDATE parking_sessions SET end_time = NOW(), status = 'closed' WHERE id = $1;",
				sessionId
			);

			// 2. Освобождаем парковочное место
			w.exec_params(
				"UPDATE parking_spaces SET status = 'free' WHERE id = $1;",
				spaceId
			);

			w.commit();
			return true;
		}
		catch (const std::exception& e) {
			std::cerr << "Ошибка БД (closeParkingSession): " << e.what() << std::endl;
			return false;
		}
	}
};