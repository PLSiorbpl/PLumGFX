#pragma once
#include <memory>

namespace plum {
    struct WindowDesc;
    class Window;
}

namespace plum::detail {
    std::unique_ptr<Window> create_window_impl(const WindowDesc& desc);
}
