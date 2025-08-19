#include <iostream>
#include <vector>
#include <string>
#include <windows.h>

struct BankAccount {
	int accountNumber{}; //Номер карты.
	std::string namePeople{}; //Имя.
	int balance{}; //Баланс счёта.
};

//Банковские операции, ввод счёта.
BankAccount banking_storage() {

	BankAccount b;

	std::cout << "Введите номер счёта: ";
	std::cin >> b.accountNumber;

	std::cout << "Введите имя владельца: ";
	std::cin >> b.namePeople;

	std::cout << "Введите баланс: ";
	std::cin >> b.balance;

	return b;
}

//Фунция изменения баланса.
void balance_operations(BankAccount& bankAccount, int newBalance) {
	bankAccount.balance = newBalance;

	std::cout << "Новый баланс у счёта " << bankAccount.accountNumber << ": " << bankAccount.balance << std::endl;
}

//Фунция ввывода счёта.
void banking_examination(const BankAccount& b) {
	std::cout << "Номер счёта: " << b.accountNumber << std::endl;
	std::cout << "Имя владельца: " << b.namePeople << std::endl;
	std::cout << "Баланс: " << b.balance << std::endl;
}

//Функция проверки (возвращает индекс или - 1, если не найдено).
int findByNumber(const std::vector<BankAccount>& bankAccount, const int& accountNumber) {
	for (int i = 0; i < bankAccount.size(); ++i) {
		if (bankAccount[i].accountNumber == accountNumber) {
			return i;
		}
	}
	return -1;
}

int main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	std::vector<BankAccount> bankAccount{};

	int operations{}; //Номер операции.

	//После выхода из цикла все счета исчезнут.
	while (true) {

		std::cout << "Выберите действие:\n";
		std::cout << "1 - Ввод нового счёта.\n";
		std::cout << "2 - Измененпие баланса счёта.\n";
		std::cout << "3 - Проверка счёта.\n";
		std::cout << "4 - Выход.\n";

		std::cin >> operations;

		if (operations == 4) 
			break;

		switch (operations)
		{
		case 1: {
			bankAccount.push_back(banking_storage());
			break;
		}
		case 2: {
			int searchNumber; //Поиск счёта.
			int newBalance; //Новый баланс.

			//Изменение баланса.

			std::cout << "Введите номер счёта: ";
			std::cin >> searchNumber;

			int index = findByNumber(bankAccount, searchNumber);

			if (index != -1) {

				std::cout << "Текущий баланс у счёта " << bankAccount[index].accountNumber << ": " << bankAccount[index].balance << std::endl;

				std::cout << "Введите новый баланс: ";
				std::cin >> newBalance;

				balance_operations(bankAccount[index], newBalance);
			}
			else {
				std::cout << "Номер счёта '" << searchNumber << "' не найден!" << std::endl;
			}

			break;
		}
		case 3: {
			int searchNumber; //Поиск счёта.

			//Показать баланс.

			std::cout << "Введите номер счёта: ";
			std::cin >> searchNumber;

			int index = findByNumber(bankAccount, searchNumber);

			if (index != -1) {
				banking_examination(bankAccount[index]);
			}
			else {
				std::cout << "Номер счёта '" << searchNumber << "' не найден!" << std::endl;
			}

			break;
		}
		default:
			std::cout << "Ошибка ввода.\n";
			break;
		}
	}

	std::cout << "Выход из прогрммы, удачи.\n";

	return 0;
}