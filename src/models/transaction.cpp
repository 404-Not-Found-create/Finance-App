#include "transaction.h"
#include <cctype>
#include <iostream>

Transaction::Transaction(
    int id,
    int account_id,
    int category_id,
    double amount,
    std::string date,
    std::string description
) : id_(id > 0 ? id : 1),
    account_id_(account_id > 0 ? account_id : 1),
    category_id_(category_id > 0 ? category_id : 1),
    amount_(amount > 0.0 ? amount : 0.0),
    date_(check_date(date) ? std::move(date) : "1970-01-01T00:00:00"),
    description_(std::move(description)) {}

int Transaction::get_id() const { return id_; }
int Transaction::get_account_id() const { return account_id_; }
int Transaction::get_category_id() const { return category_id_; }
double Transaction::get_amount() const { return amount_; }
std::string Transaction::get_date() const { return date_; }
std::string Transaction::get_description() const { return description_; }

bool Transaction::check_date(std::string_view date) const {
    if (date.size() != 19) return false;
    if (date[4] != '-' || date[7] != '-' || date[10] != 'T' || date[13] != ':' || date[16] != ':') {
        return false;
    }

    for (size_t i = 0; i < date.size(); ++i) {
        if (i == 4 || i == 7 || i == 10 || i == 13 || i == 16) continue;
        if (!std::isdigit(static_cast<unsigned char>(date[i]))) {
            return false;
        }
    }
    return true;
}

bool Transaction::change_id(int new_id) {
    if (new_id <= 0) {
        std::cout << "[ОШИБКА: ID транзакции не может быть меньше или равен 0]\n";
        return false;
    }
    id_ = new_id;
    std::cout << "Вы успешно изменили ID транзакции на " << id_ << ".\n";
    return true;
}

bool Transaction::change_account_id(int new_account_id) {
    if (new_account_id <= 0) {
        std::cout << "[ОШИБКА: ID счёта не может быть меньше или равен 0]\n";
        return false;
    }
    account_id_ = new_account_id;
    std::cout << "Вы успешно привязали транзакцию к счёту с ID " << account_id_ << ".\n";
    return true;
}

bool Transaction::change_category_id(int new_category_id) {
    if (new_category_id <= 0) {
        std::cout << "[ОШИБКА: ID категории не может быть меньше или равен 0]\n";
        return false;
    }
    category_id_ = new_category_id;
    std::cout << "Вы успешно привязали транзакцию к категории с ID " << category_id_ << ".\n";
    return true;
}

bool Transaction::change_amount(double new_amount) {
    if (new_amount <= 0.0) {
        std::cout << "[ОШИБКА: Сумма транзакции должна быть больше 0]\n";
        return false;
    }
    amount_ = new_amount;
    std::cout << "Вы успешно изменили сумму транзакции на " << amount_ << ".\n";
    return true;
}

bool Transaction::change_date(const std::string& new_date) {
    if (!check_date(new_date)) {
        std::cout << "[ОШИБКА: Неверный формат даты. Ожидается YYYY-MM-DDTHH:MM:SS]\n";
        return false;
    }
    date_ = new_date;
    std::cout << "Вы успешно изменили дату транзакции на " << date_ << ".\n";
    return true;
}

bool Transaction::change_description(const std::string& new_description) {
    if (description_ == new_description) {
        std::cout << "[ОШИБКА: Новый комментарий совпадает со старым]\n";
        return false;
    }
    description_ = new_description;
    std::cout << "Вы успешно обновили комментарий к транзакции.\n";
    return true;
}
