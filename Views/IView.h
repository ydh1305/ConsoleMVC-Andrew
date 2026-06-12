#pragma once
#include <string>
#include <vector>
#include "Models/ItemModel.h"

// View 인터페이스 — 사용자 입출력 계약.
// View 는 Model 을 읽기 전용으로 참조하며, Controller 를 직접 호출하지 않는다.
class IView {
public:
    virtual ~IView() = default;

    virtual void        showList   (const std::vector<ItemModel>& items) = 0;
    virtual void        showDetail (const ItemModel& item)               = 0;
    virtual void        showMessage(const std::string& msg)              = 0;
    virtual void        showError  (const std::string& err)              = 0;
    virtual std::string promptInput(const std::string& prompt)           = 0;
};
