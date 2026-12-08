#include <switch.h>

#define TOGGLE_ID 0x4200000000074C01ULL
#define POLL_NS   100000000LL // 100 ms; each pass also re-applies the block in case something resets it

u32 __nx_applet_type = AppletType_None;

static Service g_hidsys;

void __libnx_initheap(void) {
    static u8 heap[0x4000];
    extern void *fake_heap_start, *fake_heap_end;
    fake_heap_start = heap;
    fake_heap_end   = heap + sizeof(heap);
}

void __appInit(void) {
    if (R_FAILED(smInitialize())) return;
    // libnx picks pm:dmnt command ids by firmware version, so it must know it
    if (R_SUCCEEDED(setsysInitialize())) {
        SetSysFirmwareVersion fw;
        if (R_SUCCEEDED(setsysGetFirmwareVersion(&fw)))
            hosversionSet(MAKEHOSVERSION(fw.major, fw.minor, fw.micro));
        setsysExit();
    }
}

void __appExit(void) {}

// hid:sys 1327 [22.0.0+] SetTouchStateSuppressed(bool). Tested on 23.5.0: blocks all touch input.
static void suppress(bool on) {
    u8 in = on;
    serviceDispatchIn(&g_hidsys, 1327, in);
}

int main(void) {
    // Exit quietly instead of crashing the console at boot if unsupported or a service is missing.
    if (!hosversionAtLeast(22, 0, 0)) return 0;
    Result rc = smGetService(&g_hidsys, "hid:sys");
    if (R_FAILED(rc)) return rc;
    rc = pmdmntInitialize();
    if (R_FAILED(rc)) return rc;
    smExit();

    bool blocked = false;
    for (;;) {
        u64 pid;
        bool want = R_SUCCEEDED(pmdmntGetProcessId(&pid, TOGGLE_ID));
        if (want)
            suppress(true);
        else if (blocked)
            suppress(false);
        blocked = want;
        svcSleepThread(POLL_NS);
    }
}
