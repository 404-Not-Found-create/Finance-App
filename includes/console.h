#pragma once

#include <string>

class Console {
public:
    void run();

private:
    void show_summary();
    void handle_transactions_menu();
    void handle_categories_menu();
    void handle_accounts_menu();
    void handle_analytics_menu();
    void handle_db_menu();

    int read_int(const std::string& prompt, int min_val, int max_val) const;
    double read_double(const std::string& prompt, double min_val = 0.01) const;
    std::string read_string(const std::string& prompt, bool allow_empty = false) const;
    void wait_for_enter() const;
};
