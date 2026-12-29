#pragma once

#include "class_window_frame.hpp"
#include "window_caller.hpp"

namespace whole::window_services {

// No system cursor or class handles cross this boundary. Both calls must
// belong to the original, still-live frame, after a successful command RET.
inline cursor_resource::Table::Handle load(Client& m, Frame& f, const Step& step) {
    const auto& w = m.window;
    if (!w || !w->command || w->cursor || !w->cursors.bound_to(m.ram) ||
        w->command->stamp != m.policy.remaining() || w->command->slot != f.stack_pointer() ||
        !w->command->result || step.reg(0, 4) != w->command->result || step.flag(518) ||
        window_caller::mismatch<window_caller::Boundary::load_cursor>(m, f, 0x4014b0))
        f.reject("cursor requires the original WinMain command result and caller");
    auto result = m.window->cursors.load(f.site, f.arg(0), f.arg(1));
    if (const auto* fault = std::get_if<Status>(&result)) throw Fault{Stop::memory, f.site.va, *fault};
    if (const auto* handle = std::get_if<cursor_resource::Table::Handle>(&result)) return *handle;
    f.reject("cursor group or image unavailable");
}

inline class_window::Registry::Pending prepare(Client& m, Frame& f, const Step& step) {
    auto& w = m.window;
    if (!w || !w->command || !w->cursor || !w->field_stored || w->registered ||
        !w->cursors.bound_to(m.ram) ||
        w->command->stamp != m.policy.remaining() || Word{w->command->slot} + 4 != f.stack_pointer() ||
        window_caller::mismatch<window_caller::Boundary::register_class>(m, f, 0x4014b0))
        f.reject("class requires a live WinMain cursor field receipt");
    auto result = w->classes.prepare(m, f, step, 0x4014b0, *w->cursor);
    if (const auto* fault = std::get_if<Status>(&result)) throw Fault{Stop::memory, f.site.va, *fault};
    if (auto* token = std::get_if<class_window::Registry::Pending>(&result)) return std::move(*token);
    f.reject("unconfirmed guest window class");
}

} // namespace whole::window_services
