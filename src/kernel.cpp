#include <stdint.h>
#include <limine.h>

// 1. These records tell Limine what our kernel needs at startup.
namespace {
__attribute__((used, section(".limine_requests_start")))
volatile uint64_t start_marker[] = LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests")))
volatile uint64_t base_revision[] = LIMINE_BASE_REVISION(6);

__attribute__((used, section(".limine_requests")))
volatile limine_framebuffer_request screen_request = {
    .id = LIMINE_FRAMEBUFFER_REQUEST_ID,
    .revision = 0,
    .response = nullptr
};

__attribute__((used, section(".limine_requests_end")))
volatile uint64_t end_marker[] = LIMINE_REQUESTS_END_MARKER;
}

// 2. Once our kernel is done drawing, let the CPU wait.
[[noreturn]] static void halt() {
    for (;;) {
        asm volatile("hlt");
    }
}

// 3. Limine starts our kernel here.
extern "C" void kmain() {
    if (!LIMINE_BASE_REVISION_SUPPORTED(base_revision)) {
        halt();
    }

    auto* reply = screen_request.response;
    if (reply == nullptr || reply->framebuffer_count == 0) {
        halt();
    }

    auto* screen = reply->framebuffers[0];
    if (screen->memory_model != LIMINE_FRAMEBUFFER_RGB || screen->bpp != 32) {
        halt();
    }

    // Each array element represents one 32-bit pixel.
    auto* pixels = static_cast<volatile uint32_t*>(screen->address);
    const auto row_length = screen->pitch / sizeof(uint32_t);

    // Turn the red channel all the way up in this screen's pixel format.
    const uint32_t red = ((1u << screen->red_mask_size) - 1u)
                         << screen->red_mask_shift;

    // 4. Walk through the screen one row at a time.
    for (uint64_t y = 0; y < screen->height; ++y) {
        for (uint64_t x = 0; x < screen->width; ++x) {
            bool inside = x >= screen->width / 4 && x < 3 * screen->width / 4
                       && y >= screen->height / 4 && y < 3 * screen->height / 4;

            pixels[y * row_length + x] = inside ? red : 0;
        }
    }

    halt();
}