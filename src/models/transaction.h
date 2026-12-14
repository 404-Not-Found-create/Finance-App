#pragma once

#include <string>
#include <string_view>

struct Transaction {
private:
    int id_;
    int account_id_;
    int category_id_;
    double amount_;
    std::string date_;
    std::string description_;

public:
    Transaction(
        int id,
        int account_id,
        int category_id,
        double amount,
        std::string date,
        std::string description = ""
    );

    int get_id() const;
    int get_account_id() const;
    int get_category_id() const;
    double get_amount() const;
    std::string get_date() const;
    std::string get_description() const;

    bool change_id(int new_id);
    bool change_account_id(int new_account_id);
    bool change_category_id(int new_category_id);
    bool change_amount(double new_amount);
    bool change_date(const std::string& new_date);
    bool change_description(const std::string& new_description);

    bool check_date(std::string_view date) const;
};
