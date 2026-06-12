#pragma once
#include "IView.h"
#include <iostream>

// 콘솔 기반 View 구현체.
// std::cin / std::cout 만 사용하며, Controller 에 대한 의존성이 없다.
class ItemView : public IView {
public:
    void showList(const std::vector<ItemModel>& items) override {
        std::cout << "\n=== Item List ===\n";
        if (items.empty()) {
            std::cout << "  (empty)\n";
            return;
        }
        for (const auto& item : items) {
            std::cout << "  [" << item.id << "] "
                      << item.name << " - " << item.description
                      << (item.isActive ? "" : " [inactive]") << "\n";
        }
        std::cout << "  Total: " << items.size() << "\n";
    }

    void showDetail(const ItemModel& item) override {
        std::cout << "\n--- Item Detail ---\n";
        std::cout << "  ID       : " << item.id          << "\n";
        std::cout << "  Name     : " << item.name        << "\n";
        std::cout << "  Desc     : " << item.description << "\n";
        std::cout << "  Active   : " << (item.isActive ? "yes" : "no") << "\n";
    }

    void showMessage(const std::string& msg) override {
        std::cout << "[OK] " << msg << "\n";
    }

    void showError(const std::string& err) override {
        std::cerr << "[ERR] " << err << "\n";
    }

    std::string promptInput(const std::string& prompt) override {
        std::cout << prompt << ": ";
        std::string line;
        std::getline(std::cin, line);
        return line;
    }

    void showMenu() {
        std::cout << "\n=============================\n"
                  << " 1. List items\n"
                  << " 2. Add item\n"
                  << " 3. Edit item\n"
                  << " 4. Delete item\n"
                  << " 0. Exit\n"
                  << "=============================\n";
    }
};
