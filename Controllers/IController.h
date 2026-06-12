#pragma once

// Controller 인터페이스.
// 사용자 요청을 받아 Model 을 조작하고 View 를 갱신한다.
class IController {
public:
    virtual ~IController() = default;
    virtual void run() = 0;
};
