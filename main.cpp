#include "Views/ItemView.h"
#include "Controllers/ItemController.h"

int main() {
    // 진입점: View 생성 -> Controller 에 주입 -> 실행
    ItemView       view;
    ItemController controller(view);
    controller.run();
    return 0;
}
