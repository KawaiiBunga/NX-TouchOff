#include <switch.h>

u32 __nx_applet_type = AppletType_None;

void __libnx_initheap(void) {
    static u8 heap[0x1000];
    extern void *fake_heap_start, *fake_heap_end;
    fake_heap_start = heap;
    fake_heap_end   = heap + sizeof(heap);
}

void __appInit(void) {}
void __appExit(void) {}

int main(void) {
    for (;;) svcSleepThread(INT64_MAX);
}
