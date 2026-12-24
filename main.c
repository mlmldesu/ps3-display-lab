#include <stdbool.h>
#include <malloc.h>
#include <string.h>
#include <unistd.h>
#include <io/kb.h>
#include <rsx/rsx.h>
#include <sysutil/sysutil.h>
#include <sysutil/video.h>

#define MIB (1024 * 1024)
#define KEYBOARDS 7

static bool exit_requested;

static void system_event(u64 status, u64 param, void *userdata)
{
    (void)param;
    (void)userdata;
    if (status == SYSUTIL_EXIT_GAME)
        exit_requested = true;
}

static bool f4_pressed(void)
{
    static bool configured[KEYBOARDS];
    KbInfo info;
    if (ioKbGetInfo(&info) != 0)
        return false;

    for (int port = 0; port < KEYBOARDS; ++port) {
        if (!info.status[port]) {
            configured[port] = false;
            continue;
        }
        if (!configured[port]) {
            if (ioKbSetCodeType(port, KB_CODETYPE_RAW) != 0)
                continue;
            configured[port] = true;
        }
        KbData data;
        if (ioKbRead(port, &data) != 0)
            continue;
        for (int i = 0; i < data.nb_keycode; ++i) {
            if (data.keycode[i] == KB_RAWKEY_F4)
                return true;
        }
    }
    return false;
}

static void draw_message(u32 *pixels, int width, int height)
{
    // Each glyph has seven rows, with bit 4 at the left edge.
    static const u8 font[128][7] = {
        ['H'] = {17, 17, 17, 31, 17, 17, 17},
        ['e'] = { 0,  0, 14, 17, 31, 16, 14},
        ['l'] = {12,  4,  4,  4,  4,  4, 14},
        ['o'] = { 0,  0, 14, 17, 17, 17, 14},
        ['w'] = { 0,  0, 17, 17, 21, 21, 10},
        ['r'] = { 0,  0, 22, 25, 16, 16, 16},
        ['d'] = { 1,  1, 15, 17, 17, 17, 15},
        ['!'] = { 4,  4,  4,  4,  4,  0,  4}
    };
    const char message[] = "Hello world!";
    const int length = sizeof(message) - 1;
    const int scale = width / 160;
    const int left = (width - (6 * length - 1) * scale) / 2;
    const int top = (height - 7 * scale) / 2;

    memset(pixels, 0, width * height * sizeof(*pixels));
    for (int i = 0; i < length; ++i) {
        const u8 *glyph = font[(unsigned char)message[i]];
        for (int y = 0; y < 7 * scale; ++y) {
            u32 *row = pixels + (top + y) * width + left + i * 6 * scale;
            for (int x = 0; x < 5 * scale; ++x) {
                if (glyph[y / scale] & (16 >> (x / scale)))
                    row[x] = 0xffffffff;
            }
        }
    }
}

static bool show_message(gcmContextData *context)
{
    videoState state;
    videoResolution size;
    if (videoGetState(0, 0, &state) != 0 ||
        videoGetResolution(state.displayMode.resolution, &size) != 0)
        return false;

    videoConfiguration config = {0};
    config.resolution = state.displayMode.resolution;
    config.aspect = state.displayMode.aspect;
    config.format = VIDEO_BUFFER_FORMAT_XRGB;
    config.pitch = size.width * sizeof(u32);
    if (videoConfigure(0, &config, NULL, 0) != 0)
        return false;

    u32 offset;
    u32 *pixels = rsxMemalign(64, config.pitch * size.height);
    if (!pixels || rsxAddressToOffset(pixels, &offset) != 0 ||
        gcmSetDisplayBuffer(0, offset, config.pitch, size.width, size.height) != 0)
        return false;

    draw_message(pixels, size.width, size.height);
    gcmSetFlipMode(GCM_FLIP_VSYNC);
    gcmResetFlipStatus();
    if (gcmSetFlip(context, 0) != 0)
        return false;
    rsxFlushBuffer(context);
    return true;
}

int main(void)
{
    gcmContextData *context = NULL;
    void *host = memalign(MIB, 32 * MIB);
    if (!host || rsxInit(&context, MIB, 32 * MIB, host) != 0)
        return 1;
    if (!show_message(context))
        return 1;

    sysUtilRegisterCallback(0, system_event, NULL);
    bool keyboard_ready = ioKbInit(KEYBOARDS) == 0;
    while (!exit_requested) {
        sysUtilCheckCallback();
        if (keyboard_ready && f4_pressed())
            break;
        usleep(10000);
    }
    if (keyboard_ready)
        ioKbEnd();
    sysUtilUnregisterCallback(0);
    rsxFinish(context, 1);
    return 0;
}
