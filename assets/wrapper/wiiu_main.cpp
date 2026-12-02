#ifdef __WIIU__
#include <wut.h>
#include <proc_ui/procui.h>
#include <romfs-wiiu.h>
#include <hxcpp.h>
#include <hx/Boot.h>
#include <cstdio>

extern "C" void __hxcpp_main();

static uint32_t SaveCallback() { return 0; }

extern "C" int main(int argc, char **argv) {
    ProcUIInit(SaveCallback);
    romfsInit();

    hx::Boot();
    
    int exitCode = EXIT_SUCCESS;
    try {
        __hxcpp_main();
    } catch (Dynamic d) {
        printf("[HAXE CRASH]\n%s\n\n", String(d).c_str());
        __hx_dump_stack();
        exitCode = EXIT_FAILURE;
    }
    
    romfsExit();
    ProcUIShutdown();
    return exitCode;
}
#endif
