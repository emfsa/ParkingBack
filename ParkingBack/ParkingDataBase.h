//#pragma once
//#include <pqxx/pqxx>  
//#include <vector>
//#include <string>
//#include <iostream>
//#include "User.h"
//#include "Parking.h"
//
//using namespace std;
//
//class ParkingDataBase
//{
//private:
//	std::string _connectionString; // Храним только строку подключения
//
//public:
//	ParkingDataBase(const std::string& connStr) : _connectionString(connStr) {}
//
//	bool addUser(const User& user) {
//		try {
//			// Создаем соединение прямо внутри метода — это чисто и безопасно
//			pqxx::connection c(_connectionString);
//			pqxx::work w(c);
//
//			w.exec_params(
//				"INSERT INTO users (phone_number, name, card_number) VALUES ($1, $2, $3);",
//				user.getPhoneNumber(), user.getName(), user.getCardNumber()
//			);
//
//			w.commit();
//			return true;
//		}
//		catch (const std::exception& e) {
//			std::cerr << "Ошибка БД: " << e.what() << std::endl;
//			return false;
//		}
//	}
//
//	// Точно так же внутри findUserByPhone:
//	// pqxx::connection c(_connectionString);
//};