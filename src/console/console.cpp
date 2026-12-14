#include "Console.h"
#include <iostream>
#include <limits>
#include <stdexcept>

void Console::run() {
    while (true) {
        std::cout << "\n=== СИСТЕМА УЧЕТА ЛИЧНЫХ ФИНАНСОВ ===\n"
                  << "1. Сводка (Текущие балансы)\n"
                  << "2. Управление транзакциями\n"
                  << "3. Управление категориями\n"
                  << "4. Управление счетами\n"
                  << "5. Аналитика и отчеты\n"
                  << "6. Обслуживание базы данных\n"
                  << "0. Выход\n";

        int choice = read_int("Выберите пункт меню: ", 0, 6);

        switch (choice) {
            case 1: show_summary(); break;
            case 2: handle_transactions_menu(); break;
            case 3: handle_categories_menu(); break;
            case 4: handle_accounts_menu(); break;
            case 5: handle_analytics_menu(); break;
            case 6: handle_db_menu(); break;
            case 0:
                std::cout << "Выход из программы. До свидания!\n";
                return;
        }
    }
}

void Console::show_summary() {
    std::cout << "\n=== СВОДКА ПО СЧЕТАМ ===\n"
              << "[Заглушка: вывод балансов по всем счетам и итоговой суммы]\n";
    wait_for_enter();
}

void Console::handle_transactions_menu() {
    while (true) {
        std::cout << "\n=== ТРАНЗАКЦИИ ===\n"
                  << "1. Добавить новую транзакцию\n"
                  << "2. Показать историю (все транзакции)\n"
                  << "3. Найти транзакцию (фильтр по дате, сумме или категории)\n"
                  << "4. Редактировать транзакцию\n"
                  << "5. Удалить транзакцию\n"
                  << "0. Назад в главное меню\n";

        int choice = read_int("Выберите действие: ", 0, 5);
        if (choice == 0) return;

        switch (choice) {
            case 1: std::cout << "[Заглушка: добавление транзакции]\n"; break;
            case 2: std::cout << "[Заглушка: таблица всех транзакций]\n"; break;
            case 3: std::cout << "[Заглушка: фильтрация транзакций]\n"; break;
            case 4: std::cout << "[Заглушка: редактирование транзакции]\n"; break;
            case 5: std::cout << "[Заглушка: удаление транзакции]\n"; break;
        }
    }
}

void Console::handle_categories_menu() {
    while (true) {
        std::cout << "\n=== КАТЕГОРИИ ===\n"
                  << "1. Список всех категорий\n"
                  << "2. Добавить новую категорию\n"
                  << "3. Переименовать категорию\n"
                  << "4. Удалить категорию\n"
                  << "0. Назад в главное меню\n";

        int choice = read_int("Выберите действие: ", 0, 4);
        if (choice == 0) return;

        switch (choice) {
            case 1: std::cout << "[Заглушка: список категорий]\n"; break;
            case 2: std::cout << "[Заглушка: создание категории]\n"; break;
            case 3: std::cout << "[Заглушка: переименование категории]\n"; break;
            case 4: std::cout << "[Заглушка: удаление категории]\n"; break;
        }
    }
}

void Console::handle_accounts_menu() {
    while (true) {
        std::cout << "\n=== СЧЕТА ===\n"
                  << "1. Список всех счетов\n"
                  << "2. Добавить новый счет\n"
                  << "3. Изменить название или валюту счета\n"
                  << "4. Удалить счет\n"
                  << "0. Назад в главное меню\n";

        int choice = read_int("Выберите действие: ", 0, 4);
        if (choice == 0) return;

        switch (choice) {
            case 1: std::cout << "[Заглушка: список счетов]\n"; break;
            case 2: std::cout << "[Заглушка: создание счета]\n"; break;
            case 3: std::cout << "[Заглушка: изменение счета]\n"; break;
            case 4: std::cout << "[Заглушка: удаление счета]\n"; break;
        }
    }
}

void Console::handle_analytics_menu() {
    while (true) {
        std::cout << "\n=== АНАЛИТИКА ===\n"
                  << "1. Доходы и расходы за период (с даты по дату)\n"
                  << "2. Топ-5 категорий расходов за период\n"
                  << "3. Динамика баланса по счетам за месяц\n"
                  << "4. Отчет по конкретному счету за период\n"
                  << "0. Назад в главное меню\n";

        int choice = read_int("Выберите действие: ", 0, 4);
        if (choice == 0) return;

        switch (choice) {
            case 1: std::cout << "[Заглушка: доходы и расходы за период]\n"; break;
            case 2: std::cout << "[Заглушка: топ-5 категорий расходов]\n"; break;
            case 3: std::cout << "[Заглушка: динамика баланса за месяц]\n"; break;
            case 4: std::cout << "[Заглушка: отчет по счету]\n"; break;
        }
    }
}

void Console::handle_db_menu() {
    while (true) {
        std::cout << "\n=== ОБСЛУЖИВАНИЕ БД ===\n"
                  << "1. Сохранить данные на диск\n"
                  << "2. Загрузить данные из файла\n"
                  << "3. Экспорт данных в резервный файл\n"
                  << "4. Импорт данных из резервного файла\n"
                  << "5. Очистить базу данных\n"
                  << "0. Назад в главное меню\n";

        int choice = read_int("Выберите действие: ", 0, 5);
        if (choice == 0) return;

        switch (choice) {
            case 1: std::cout << "[Заглушка: сохранение на диск]\n"; break;
            case 2: std::cout << "[Заглушка: загрузка из файла]\n"; break;
            case 3: std::cout << "[Заглушка: экспорт в резервный файл]\n"; break;
            case 4: std::cout << "[Заглушка: импорт из резервного файла]\n"; break;
            case 5: std::cout << "[Заглушка: очистка БД]\n"; break;
        }
    }
}

int Console::read_int(const std::string& prompt, int min_val, int max_val) const {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return 0;
        }

        try {
            size_t pos = 0;
            int value = std::stoi(line, &pos);
            // Проверяем, что после числа нет мусора вроде "12abc"
            while (pos < line.size() && std::isspace(static_cast<unsigned char>(line[pos]))) {
                ++pos;
            }
            if (pos != line.size()) {
                throw std::invalid_argument("extra characters");
            }
            if (value < min_val || value > max_val) {
                std::cout << "[ОШИБКА: Введите число от " << min_val << " до " << max_val << "]\n";
                continue;
            }
            return value;
        } catch (...) {
            std::cout << "[ОШИБКА: Некорректный ввод. Введите целое число]\n";
        }
    }
}

double Console::read_double(const std::string& prompt, double min_val) const {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return min_val;
        }

        for (char& c : line) {
            if (c == ',') c = '.';
        }

        try {
            size_t pos = 0;
            double value = std::stod(line, &pos);
            while (pos < line.size() && std::isspace(static_cast<unsigned char>(line[pos]))) {
                ++pos;
            }
            if (pos != line.size()) {
                throw std::invalid_argument("extra characters");
            }
            if (value < min_val) {
                std::cout << "[ОШИБКА: Значение не может быть меньше " << min_val << "]\n";
                continue;
            }
            return value;
        } catch (...) {
            std::cout << "[ОШИБКА: Некорректный ввод. Введите число (например, 150.50)]\n";
        }
    }
}

std::string Console::read_string(const std::string& prompt, bool allow_empty) const {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return "";
        }

        if (!allow_empty && line.empty()) {
            std::cout << "[ОШИБКА: Поле не может быть пустым]\n";
            continue;
        }
        return line;
    }
}

void Console::wait_for_enter() const {
    std::cout << "\n[Нажмите Enter для возврата в меню]";
    std::string dummy;
    std::getline(std::cin, dummy);
}
