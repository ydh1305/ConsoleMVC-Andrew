# ConsoleMVC-Andrew

C++ 콘솔 애플리케이션 기반의 **MVC 패턴 PoC** 프로젝트입니다.

---

## 개요

Model / View / Controller 세 레이어의 역할을 명확하게 분리하고,  
각 레이어 간 의존성 방향이 올바르게 유지되는지 C++ 코드로 검증하는 것이 목적입니다.

도메인 예제로 **Item CRUD** (추가 / 목록 / 수정 / 삭제) 를 사용합니다.

---

## 개발 환경

| 항목 | 내용 |
|---|---|
| 언어 | C++17 |
| IDE | Visual Studio 2022 |
| 컴파일러 | MSVC v143 |
| 플랫폼 | x64 |
| 소스 인코딩 | UTF-8 (`/utf-8` 옵션 적용) |

---

## 프로젝트 구조

```
ConsoleMVC-Andrew/
├── ConsoleMVC-Andrew.sln               # Visual Studio 솔루션 파일
├── ConsoleMVC-Andrew.vcxproj           # C++ 프로젝트 설정 (C++17, x64)
├── ConsoleMVC-Andrew.vcxproj.filters   # Solution Explorer 폴더 구성
├── main.cpp                            # 진입점
│
├── Models/
│   ├── IModel.h                        # Model 마커 기반 클래스
│   └── ItemModel.h                     # 도메인 엔티티
│
├── Views/
│   ├── IView.h                         # View 순수 가상 인터페이스
│   └── ItemView.h                      # 콘솔 입출력 구현체
│
└── Controllers/
    ├── IController.h                   # Controller 순수 가상 인터페이스
    └── ItemController.h                # Item CRUD 흐름 조율
```

---

## MVC 레이어 역할 분리

### Model
> **외부 의존 없음** — View 도, Controller 도 참조하지 않는다.

| 파일 | 역할 |
|---|---|
| `IModel.h` | 모든 Model의 마커 기반 클래스. 가상 소멸자만 선언. |
| `ItemModel.h` | 도메인 엔티티. `id / name / description / isActive` 필드 보유. |

```cpp
struct ItemModel : public IModel {
    int         id;
    std::string name;
    std::string description;
    bool        isActive = true;
};
```

---

### View
> **Model 읽기 전용 참조** — Controller 를 직접 호출하지 않는다.

| 파일 | 역할 |
|---|---|
| `IView.h` | 입출력 계약 정의. `showList / showDetail / showMessage / showError / promptInput` |
| `ItemView.h` | `std::cin / std::cout` 기반 콘솔 구현체. 메뉴 출력 포함. |

```cpp
class IView {
    virtual void        showList   (const std::vector<ItemModel>& items) = 0;
    virtual void        showDetail (const ItemModel& item)               = 0;
    virtual void        showMessage(const std::string& msg)              = 0;
    virtual void        showError  (const std::string& err)              = 0;
    virtual std::string promptInput(const std::string& prompt)           = 0;
};
```

---

### Controller
> **Model + View 참조** — 사용자 요청을 받아 Model 을 조작하고 View 를 갱신하는 중재자.

| 파일 | 역할 |
|---|---|
| `IController.h` | `run()` 단일 메서드 계약. |
| `ItemController.h` | 메뉴 루프, CRUD 로직, ID 검색 헬퍼 구현. in-memory `std::vector<ItemModel>` 저장소 사용. |

---

### 의존성 방향 요약

```
main.cpp
  │
  ├─ ItemView       (IView 구현)
  │     └─ ItemModel 읽기 전용 참조
  │
  └─ ItemController (IController 구현)
        ├─ ItemModel 읽기/쓰기
        └─ ItemView  호출
```

---

## 빌드 및 실행

### Visual Studio GUI (권장)

1. `ConsoleMVC-Andrew.sln` 을 Visual Studio 2022 에서 열기
2. 구성 `Debug` / 플랫폼 `x64` 확인
3. **빌드 → 솔루션 빌드** `Ctrl+Shift+B`
4. **디버그 → 디버깅하지 않고 시작** `Ctrl+F5`

빌드 결과물: `build/Debug/ConsoleMVC-Andrew.exe`

### Developer Command Prompt

```bat
cd ConsoleMVC-Andrew
cl.exe /std:c++17 /EHsc /utf-8 main.cpp /I. /Fe:ConsoleMVC-Andrew.exe
ConsoleMVC-Andrew.exe
```

---

## 실행 화면

```
=============================
 1. List items
 2. Add item
 3. Edit item
 4. Delete item
 0. Exit
=============================
Select: 2
Name: Keyboard
Description: Mechanical keyboard
[OK] Added item 'Keyboard' (id=1)

Select: 1

=== Item List ===
  [1] Keyboard - Mechanical keyboard
  Total: 1

Select: 3

=== Item List ===
  [1] Keyboard - Mechanical keyboard
  Total: 1
Edit id: 1
New name (blank=keep): Keyboard Pro
New desc (blank=keep):
[OK] Updated.

--- Item Detail ---
  ID       : 1
  Name     : Keyboard Pro
  Desc     : Mechanical keyboard
  Active   : yes

Select: 4

=== Item List ===
  [1] Keyboard Pro - Mechanical keyboard
  Total: 1
Delete id: 1
[OK] Deleted 'Keyboard Pro'

Select: 0
[OK] Bye.
```

---

## 핵심 설계 원칙

1. **단방향 의존** — Model → View → Controller 순으로 알지 못하는 방향 유지
2. **인터페이스 기반** — `IModel / IView / IController` 순수 가상 클래스로 계약 정의
3. **진입점 조립** — `main.cpp` 에서만 구체 클래스를 생성하고 의존성을 주입
4. **레이어 교체 가능** — `ItemView` 를 GUI View 로 교체해도 Controller / Model 수정 불필요
