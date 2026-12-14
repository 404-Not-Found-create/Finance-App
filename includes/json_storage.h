#pragma once

#include "account.h"
#include "category.h"
#include "transaction.h"
#include <string>
#include <vector>

class JsonStorage {
public:
    static bool save(
        const std::string& filename,
        const std::vector<Account>& accounts,
        const std::vector<Category>& categories,
        const std::vector<Transaction>& transactions
    );

    static bool load(
        const std::string& filename,
        std::vector<Account>& accounts,
        std::vector<Category>& categories,
        std::vector<Transaction>& transactions
    );

private:
    static std::string get_string_value(const std::string& line, const std::string& key);
    static double get_number_value(const std::string& line, const std::string& key);
};
