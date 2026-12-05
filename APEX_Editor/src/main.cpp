#ifdef _WIN32
#include <windows.h>
extern "C" {
    // Forces NVIDIA Optimus drivers to select your RTX 4050
    __declspec(dllexport) DWORD NvOptimusEnablement = 0x00000001;
    // Forces AMD Switchable Graphics to select dedicated GPU (good practice)
    __declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
}
#endif


#include "app/Log.h"
#include "app/Backend.h"

int main() {
    Log::Init();

    Backend app(1600, 900, " // APEX Editor // ");
    app.Run();

    Log::Shutdown();
    return 0;
}