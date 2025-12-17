/*Задача: "Банк та списання коштів"
Створити власний клас винятку
Напишіть свій клас, що успадковується від exception :
class NotEnoughFundsException, NegativeAmountException.
	Власний exception повинен :
мати перевизначений метод what();
зберігати у собі повідомлення про помилку.
Створити клас BankAccount
Клас повинен містити :
string owner — ім’я власника;
double balance — поточний баланс;
конструктор;
метод deposit(double amount) — поповнення;
метод withdraw(double amount) — списання грошей.
Логіка методів
При поповненні(deposit) :
	якщо amount <= 0 → кинути ваш NegativeAmountException.
	При знятті(withdraw) :
	якщо amount <= 0 → NegativeAmountException
	якщо amount > balance → NotEnoughFundsException
	У main() протестувати роботу
	Створити об’єкт :
BankAccount acc("Ivan", 500);
Спробувати:
успішно поповнити;
успішно зняти;
спробувати зняти більше, ніж є → має вилетіти виняток;
спробувати поповнити від’ємним числом → теж виняток.
Використати try / catch.*/

#include<iostream>
#include<exception>

class BankException :public std::exception
{
protected:
	
	const char* message;

public:
	BankException(const char* msg) :message(msg) {}
	const char* what() const noexcept override
	{
		return message;
	}
};

class NegativeAmountException :public BankException
{
public:

	NegativeAmountException(const char* msg = "Amount must be positive.") 
		:BankException(msg) {}
};

class NotEnoughFundsException : public BankException
{
public:

	NotEnoughFundsException(const char* msg = "Not enough funds for the operation.")
		:BankException(msg) {}
};

class BankAccount
{
	std::string owner;
	double balance;

public:

	BankAccount(std::string owner_name, double initial_balance = 0.0)
		:owner(owner_name), balance(initial_balance) 
	{
		std::cout << "Account for " << this->owner << " created. Opening balance: "
			<< this->balance << std::endl;
	}
	
	void deposit(double amount)
	{
		if (amount <= 0)
			throw NegativeAmountException("Replenishment error: Amount must be positive.");
		balance += amount;
		std::cout << "Top up on " << amount << ". New Balance: " << balance << std::endl;
	}

	void withdraw(double amount)
	{
		if (amount <= 0)
			throw NegativeAmountException("Withdrawal error: Amount must be positive.");
		if (amount > balance)
			throw NotEnoughFundsException("Withdrawal error: Insufficient funds in the account.");
		balance -= amount;
		std::cout << "Withdrawal " << amount << ". New Balance: " << balance << std::endl;
	}

	double get_balance() const
	{
		return balance;
	}

	std::string get_owner() const
	{
		return owner;
	}
};

int main()
{
	BankAccount account("Ivan", 500.0);
	try
	{		
		account.deposit(100.0);
		account.withdraw(50.0);
		//account.withdraw(1000.0);
		account.deposit(-100);
	}
	catch (const NotEnoughFundsException& ex)
	{
		std::cerr << "\nNot enough money: " << ex.what() << std::endl;
	}
	catch (const NegativeAmountException& ex)
	{
		std::cerr << "\nNegative sum: " << ex.what() << std::endl;
	}
	catch (const BankException& ex)
	{
		std::cerr << "\nGeneral banking error: " << ex.what() << std::endl;
	}
	catch (const std::exception& ex)
	{
		std::cerr << "\nUnknown standard error: " << ex.what() << std::endl;
	}

	std::cout << "\nFinal account Balance '" << account.get_owner()
		<< "': " << account.get_balance() << std::endl;
		
}