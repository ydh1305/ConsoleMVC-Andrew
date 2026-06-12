# ConsoleMVC-Andrew

C++ 콘솔 애플리케이션 기반 MVC 패턴 PoC 프로젝트.

## 목적

Model / View / Controller 세 레이어의 역할 분리와 의존성 방향을 C++ 코드로 검증한다.

## 프로젝트 구조

```
ConsoleMVC-Andrew/
├── ConsoleMVC-Andrew.sln           # Visual Studio 솔루션
├── ConsoleMVC-Andrew.vcxproj       # VS C++ 프로젝트 (C++17, x64)
├── ConsoleMVC-Andrew.vcxproj.filters
├── main.cpp                        # 진입점 — 객체 조립 후 실행
├── Models/
│   ├── IModel.h                    # Model 마커 기반 클래스
│   └── ItemModel.h                 # 도메인 엔티티 (데이터만)
├── Views/
│   ├── IView.h                     # View 순수 가상 인터페이스
│   └── ItemView.h                  # 콘솔 입출력 구현체
└── Controllers/
    ├── IController.h               # Controller 순수 가상 인터페이스
    └── ItemController.h            # CRUD 흐름 조율
```

## 레이어 역할 및 의존 규칙

| 레이어 | 책임 | 의존 방향 |
|---|---|---|
| **Model** | 도메인 데이터 표현, 비즈니스 규칙 | 외부 의존 없음 |
| **View** | std::cin / std::cout 입출력, 화면 포맷 | Model 읽기 전용 참조 |
| **Controller** | 요청 수신 → Model 갱신 → View 호출 | Model + View 참조 |

> View 는 Controller 를 직접 호출하지 않는다.  
> Model 은 View / Controller 를 알지 못한다.

## Visual Studio 빌드 및 실행

1. `ConsoleMVC-Andrew.sln` 을 Visual Studio 2022 에서 열기
2. 구성 `Debug` / 플랫폼 `x64` 확인
3. **빌드 → 솔루션 빌드** (`Ctrl+Shift+B`)
4. **디버그 → 디버깅하지 않고 시작** (`Ctrl+F5`)

## 개발 환경

- C++17
- Visual Studio 2022, MSVC v143
- 플랫폼 x64
- 소스 인코딩 UTF-8 (`/utf-8` 컴파일러 옵션 적용)
