#pragma once

#include <array>
#include <string>
#include <string_view>

struct Category {
private:
    int id_;
    std::string name_;
    std::string type_;

    static constexpr std::array<std::string_view, 2> kAllowedTypes = {
        "Доход", "Расход"
    };

public:
    Category(
        int id,
        std::string name,
        std::string type
    );

    int get_id() const;
    std::string get_name() const;
    std::string get_type() const;

    bool change_id(int new_id);
    bool rename(const std::string& new_name);
    bool change_type(const std::string& new_type);

    bool check_type(const std::string& type) const;
};
