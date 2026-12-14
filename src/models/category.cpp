#include "category.h"
#include <iostream>

Category::Category(
    int id,
    std::string name,
    std::string type
) : id_(id > 0 ? id : 1),
    name_(std::move(name)),
    type_(check_type(type) ? std::move(type) : "Расход") {}

int Category::get_id() const { return id_; }
std::string Category::get_name() const { return name_; }
std::string Category::get_type() const { return type_; }

bool Category::check_type(const std::string& type) const {
    for (std::string_view allowed : kAllowedTypes) {
        if (allowed == type) {
            return true;
        }
    }
    return false;
}

bool Category::change_id(int new_id) {
    if (new_id <= 0) {
        std::cout << "[ОШИБКА: ID категории не может быть меньше или равен 0]\n";
        return false;
    }
    id_ = new_id;
    std::cout << "Вы успешно изменили ID категории на " << id_ << ".\n";
    return true;
}

bool Category::rename(const std::string& new_name) {
    if (new_name.empty()) {
        std::cout << "[ОШИБКА: Название категории не может быть пустым]\n";
        return false;
    }
    if (name_ == new_name) {
        std::cout << "[ОШИБКА: Вы ввели то же самое название категории]\n";
        return false;
    }
    name_ = new_name;
    std::cout << "Вы успешно переименовали категорию в «" << name_ << "».\n";
    return true;
}

bool Category::change_type(const std::string& new_type) {
    if (type_ == new_type) {
        std::cout << "[ОШИБКА: Категория уже имеет тип «" << new_type << "»]\n";
        return false;
    }
    if (!check_type(new_type)) {
        std::cout << "[ОШИБКА: Тип категории может быть только «Доход» или «Расход»]\n";
        return false;
    }
    type_ = new_type;
    std::cout << "Вы успешно сменили тип категории на «" << type_ << "».\n";
    return true;
}
