#pragma once

#include <array>
#include <map>
#include <string>
#include <string_view>

struct Account {
private:
    int id_;
    std::string name_;
    std::string currency_;
    double balance_;

    static constexpr std::array<std::string_view, 7> kAllowedCurrencies = {
        "RUB", "USD", "EUR", "CNY", "GBP", "JPY", "CHF"
    };

    static inline const std::map<std::string_view, std::map<std::string_view, double>> kExchangeRates = {
        {"RUB", {{"RUB", 1.000000}, {"USD", 0.012078}, {"EUR", 0.011136}, {"CNY", 0.080967}, {"GBP", 0.009282}, {"JPY", 1.943570}, {"CHF", 0.010325}}},
        {"USD", {{"RUB", 82.796100}, {"USD", 1.000000}, {"EUR", 0.921998}, {"CNY", 6.703758}, {"GBP", 0.768521}, {"JPY", 160.920047}, {"CHF", 0.854900}}},
        {"EUR", {{"RUB", 89.800700}, {"USD", 1.084601}, {"EUR", 1.000000}, {"CNY", 7.270900}, {"GBP", 0.833539}, {"JPY", 174.533980}, {"CHF", 0.927225}}},
        {"CNY", {{"RUB", 12.350700}, {"USD", 0.149170}, {"EUR", 0.137535}, {"CNY", 1.000000}, {"GBP", 0.114640}, {"JPY", 24.004455}, {"CHF", 0.127525}}},
        {"GBP", {{"RUB", 107.734300}, {"USD", 1.301200}, {"EUR", 1.199704}, {"CNY", 8.722931}, {"GBP", 1.000000}, {"JPY", 209.389194}, {"CHF", 1.112396}}},
        {"JPY", {{"RUB", 0.514517}, {"USD", 0.006214}, {"EUR", 0.005730}, {"CNY", 0.041659}, {"GBP", 0.004776}, {"JPY", 1.000000}, {"CHF", 0.005313}}},
        {"CHF", {{"RUB", 96.848900}, {"USD", 1.169728}, {"EUR", 1.078487}, {"CNY", 7.841572}, {"GBP", 0.898961}, {"JPY", 188.232653}, {"CHF", 1.000000}}}
    };

public:
    Account(
        int id,
        std::string name,
        std::string currency,
        double initial_balance
    );

    bool change_id(int new_id);
    bool rename(const std::string& new_name);
    bool change_currency(const std::string& new_currency);
    bool deposit(double amount);
    bool spend(double amount);

    int get_id() const;
    std::string get_name() const;
    std::string get_currency() const;
    double get_balance() const;

    bool check_currency(const std::string& currency) const;
};
