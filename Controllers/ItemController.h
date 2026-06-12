#pragma once
#include "IController.h"
#include "Models/ItemModel.h"
#include "Views/ItemView.h"
#include <vector>
#include <algorithm>

// Item CRUD 흐름을 조율하는 Controller.
// Model(데이터) <-> View(입출력) 사이의 중재자 역할만 수행한다.
class ItemController : public IController {
public:
    explicit ItemController(ItemView& view) : _view(view) {}

    void run() override {
        while (true) {
            _view.showMenu();
            std::string cmd = _view.promptInput("Select");

            if      (cmd == "1") listItems();
            else if (cmd == "2") addItem();
            else if (cmd == "3") editItem();
            else if (cmd == "4") deleteItem();
            else if (cmd == "0") { _view.showMessage("Bye."); break; }
            else                  _view.showError("Invalid input.");
        }
    }

private:
    ItemView&              _view;
    std::vector<ItemModel> _store;
    int                    _nextId = 1;

    // ── CRUD ─────────────────────────────────────────────────────

    void listItems() {
        _view.showList(_store);
    }

    void addItem() {
        std::string name = _view.promptInput("Name");
        if (name.empty()) { _view.showError("Name is required."); return; }

        std::string desc = _view.promptInput("Description");
        int id = _nextId++;
        _store.emplace_back(id, name, desc);
        _view.showMessage("Added item '" + name + "' (id=" + std::to_string(id) + ")");
    }

    void editItem() {
        _view.showList(_store);
        ItemModel* item = pickById("Edit id");
        if (!item) return;

        std::string name = _view.promptInput("New name (blank=keep)");
        std::string desc = _view.promptInput("New desc (blank=keep)");
        if (!name.empty()) item->name = name;
        if (!desc.empty()) item->description = desc;

        _view.showMessage("Updated.");
        _view.showDetail(*item);
    }

    void deleteItem() {
        _view.showList(_store);
        ItemModel* item = pickById("Delete id");
        if (!item) return;

        std::string name = item->name;
        int targetId = item->id;
        _store.erase(
            std::remove_if(_store.begin(), _store.end(),
                [targetId](const ItemModel& i){ return i.id == targetId; }),
            _store.end());
        _view.showMessage("Deleted '" + name + "'");
    }

    // ── helpers ──────────────────────────────────────────────────

    ItemModel* pickById(const std::string& prompt) {
        std::string raw = _view.promptInput(prompt);
        int id = 0;
        try { id = std::stoi(raw); }
        catch (...) { _view.showError("Enter a number."); return nullptr; }

        auto it = std::find_if(_store.begin(), _store.end(),
            [id](const ItemModel& i){ return i.id == id; });
        if (it == _store.end()) {
            _view.showError("ID " + std::to_string(id) + " not found.");
            return nullptr;
        }
        return &(*it);
    }
};
