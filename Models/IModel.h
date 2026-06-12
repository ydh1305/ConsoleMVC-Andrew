#pragma once

// Model 레이어 마커 기반 클래스.
// Model 은 View / Controller 에 대한 의존성을 가지지 않는다.
class IModel {
public:
    virtual ~IModel() = default;
};
