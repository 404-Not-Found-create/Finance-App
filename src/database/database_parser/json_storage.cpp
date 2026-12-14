#include "json_storage.h"
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>

std::string JsonStorage::get_string_value(const std::string& line, const std::string& key) {
    std::string search = "\"" + key + "\": \"";
    size_t start = line.find(search);
    if (start == std::string::npos) {
        return "";
    }
    start += search.size();

    size_t end = line.find('"', start);
    if (end == std::string::npos) {
        return "";
    }
    return line.substr(start, end - start);
}

double JsonStorage::get_number_value(const std::string& line, const std::string& key) {
    std::string search = "\"" + key + "\": ";
    size_t start = line.find(search);
    if (start == std::string::npos) {
        return 0.0;
    }
    start += search.size();

    size_t end = line.find_first_of(",}", start);
    std::string number_str = line.substr(start, end - start);
    return std::stod(number_str);
}

bool JsonStorage::save(
    const std::string& filename,
    const std::vector<Account>& accounts,
    const std::vector<Category>& categories,
    const std::vector<Transaction>& transactions
) {
    std::string temp_file = filename + ".tmp";
    std::ofstream file(temp_file);
    if (!file.is_open()) {
        std::cout << "[ОШИБКА: Не удалось создать временный файл]\n";
        return false;
    }

    file << std::fixed << std::setprecision(2);
    file << "{\n";

    file << "  \"accounts\": [\n";
    for (size_t i = 0; i < accounts.size(); ++i) {
        file << "    {\"id\": " << accounts[i].get_id()
             << ", \"name\": \"" << accounts[i].get_name() << "\""
             << ", \"currency\": \"" << accounts[i].get_currency() << "\""
             << ", \"balance\": " << accounts[i].get_balance() << "}";
        if (i + 1 < accounts.size()) file << ",";
        file << "\n";
    }
    file << "  ],\n";

    file << "  \"categories\": [\n";
    for (size_t i = 0; i < categories.size(); ++i) {
        file << "    {\"id\": " << categories[i].get_id()
             << ", \"name\": \"" << categories[i].get_name() << "\""
             << ", \"type\": \"" << categories[i].get_type() << "\"}";
        if (i + 1 < categories.size()) file << ",";
        file << "\n";
    }
    file << "  ],\n";

    // Записываем транзакции
    file << "  \"transactions\": [\n";
    for (size_t i = 0; i < transactions.size(); ++i) {
        file << "    {\"id\": " << transactions[i].get_id()
             << ", \"account_id\": " << transactions[i].get_account_id()
             << ", \"category_id\": " << transactions[i].get_category_id()
             << ", \"amount\": " << transactions[i].get_amount()
             << ", \"date\": \"" << transactions[i].get_date() << "\""
             << ", \"description\": \"" << transactions[i].get_description() << "\"}";
        if (i + 1 < transactions.size()) file << ",";
        file << "\n";
    }
    file << "  ]\n";
    file << "}\n";

    file.close();

    std::remove(filename.c_str());
    if (std::rename(temp_file.c_str(), filename.c_str()) != 0) {
        std::cout << "[ОШИБКА: Не удалось сохранить файл базы данных]\n";
        return false;
    }

    return true;
}

bool JsonStorage::load(
    const std::string& filename,
    std::vector<Account>& accounts,
    std::vector<Category>& categories,
    std::vector<Transaction>& transactions
) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    accounts.clear();
    categories.clear();
    transactions.clear();

    std::string section = "";
    std::string line;

    while (std::getline(file, line)) {
        if (line.find("\"accounts\":") != std::string::npos) {
            section = "accounts";
            continue;
        }
        if (line.find("\"categories\":") != std::string::npos) {
            section = "categories";
            continue;
        }
        if (line.find("\"transactions\":") != std::string::npos) {
            section = "transactions";
            continue;
        }

        if (line.find('{') != std::string::npos && line.find('}') != std::string::npos) {
            if (section == "accounts") {
                int id = static_cast<int>(get_number_value(line, "id"));
                std::string name = get_string_value(line, "name");
                std::string currency = get_string_value(line, "currency");
                double balance = get_number_value(line, "balance");
                accounts.push_back(Account(id, name, currency, balance));
            } else if (section == "categories") {
                int id = static_cast<int>(get_number_value(line, "id"));
                std::string name = get_string_value(line, "name");
                std::string type = get_string_value(line, "type");
                categories.push_back(Category(id, name, type));
            } else if (section == "transactions") {
                int id = static_cast<int>(get_number_value(line, "id"));
                int account_id = static_cast<int>(get_number_value(line, "account_id"));
                int category_id = static_cast<int>(get_number_value(line, "category_id"));
                double amount = get_number_value(line, "amount");
                std::string date = get_string_value(line, "date");
                std::string description = get_string_value(line, "description");
                transactions.push_back(Transaction(id, account_id, category_id, amount, date, description));
            }
        }
    }

    return true;
}
