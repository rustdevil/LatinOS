#pragma once

namespace panic_system::internal {
    void kernel_panic_impl(const char *message, const char *file, int line);
}

#define panic(msg) panic_system::internal::kernel_panic_impl(msg, __FILE__, __LINE__)
