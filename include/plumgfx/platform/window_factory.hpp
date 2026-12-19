#pragma once
#include <memory>

namespace plum {
    struct WindowDesc;
}

namespace plum::detail {
    class WindowImpl;

    std::unique_ptr<WindowImpl> create_window_impl(const WindowDesc& desc);
}
