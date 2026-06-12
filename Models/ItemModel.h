#pragma once
#include "IModel.h"
#include <string>

// 도메인 엔티티 — 순수 데이터만 보유하며 외부 레이어를 참조하지 않는다.
struct ItemModel : public IModel {
    int         id          = 0;
    std::string name;
    std::string description;
    bool        isActive    = true;

    ItemModel() = default;
    ItemModel(int id, std::string name, std::string description, bool isActive = true)
        : id(id)
        , name(std::move(name))
        , description(std::move(description))
        , isActive(isActive)
    {}
};
