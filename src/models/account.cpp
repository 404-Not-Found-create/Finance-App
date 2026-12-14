#include "account.h"
#include <iostream>

Account::Account(
    int id,
    std::string name,
    std::string currency,
    double initial_balance
) : id_(id > 0 ? id : 1),
    name_(std::move(name)),
    currency_(check_currency(currency) ? std::move(currency) : "RUB"),
    balance_(initial_balance >= 0.0 ? initial_balance : 0.0) {}

int Account::get_id() const { return id_; }
std::string Account::get_name() const { return name_; }
std::string Account::get_currency() const { return currency_; }
double Account::get_balance() const { return balance_; }

bool Account::check_currency(const std::string& currency) const {
    for (std::string_view allowed : kAllowedCurrencies) {
        if (allowed == currency) {
            return true;
        }
    }
    return false;
}

bool Account::change_id(int new_id) {
    if (new_id <= 0) {
        std::cout << "[ОШИБКА: ID счёта не может быть меньше или равен 0]\n";
        return false;
    }
    id_ = new_id;
    std::cout << "Вы успешно изменили ID счёта на " << id_ << ".\n";
    return true;
}

bool Account::rename(const std::string& new_name) {
    if (new_name.empty()) {
        std::cout << "[ОШИБКА: Название счёта не может быть пустым]\n";
        return false;
    }
    if (name_ == new_name) {
        std::cout << "[ОШИБКА: Вы ввели то же самое название счёта]\n";
        return false;
    }
    name_ = new_name;
    std::cout << "Вы успешно переименовали счёт в «" << name_ << "».\n";
    return true;
}

bool Account::change_currency(const std::string& new_currency) {
    if (currency_ == new_currency) {
        std::cout << "[ОШИБКА: Счёт уже открыт в валюте " << new_currency << "]\n";
        return false;
    }
    if (!check_currency(new_currency)) {
        std::cout << "[ОШИБКА: Неподдерживаемая валюта (" << new_currency << ")]\n";
        return false;
    }

    double rate = kExchangeRates.at(currency_).at(new_currency);
    balance_ *= rate;
    currency_ = new_currency;
    std::cout << "Вы успешно перевели счёт в валюту " << currency_ << ".\n";
    return true;
}

bool Account::deposit(double amount) {
    if (amount == 0.0) {
        std::cout << "[ОШИБКА: Сумма пополнения не может равняться нулю]\n";
        return false;
    }
    if (amount < 0.0) {
        std::cout << "[ОШИБКА: Сумма пополнения не может быть отрицательной]\n";
        return false;
    }

    balance_ += amount;
    std::cout << "Вы успешно пополнили счёт на " << amount << " " << currency_ << ".\n";
    return true;
}

bool Account::spend(double amount) {
    if (amount == 0.0) {
        std::cout << "[ОШИБКА: Сумма списания не может равняться нулю]\n";
        return false;
    }
    if (amount < 0.0) {
        std::cout << "[ОШИБКА: Сумма списания не может быть отрицательной]\n";
        return false;
    }
    if (amount > balance_) {
        std::cout << "[ОШИБКА: Недостаточно средств на счёте]\n";
        return false;
    }

    balance_ -= amount;
    std::cout << "Вы успешно списали со счёта " << amount << " " << currency_ << ".\n";
    return true;
}
