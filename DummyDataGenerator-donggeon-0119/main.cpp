#include "Controller/AppController.h"

#if defined(_WIN32)
#include <windows.h>
#endif

int main()
{
#if defined(_WIN32)
    // 소스 코드가 UTF-8로 저장되어 있으므로 콘솔 입출력도 UTF-8로 맞춘다.
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    AppController controller;
    controller.Run();
    return 0;
}
