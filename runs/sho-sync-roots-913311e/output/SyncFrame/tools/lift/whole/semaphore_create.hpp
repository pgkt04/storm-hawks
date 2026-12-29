#pragma once

#include "mutex_create.hpp"
#include "semaphore_sites.hpp"

namespace whole {

inline void semaphore_create(Client& m, Frame& f) {
    const auto& row = sync_frame_detail::preflight<semaphore_guest::rules, 4>(m, f);
    if (f.arg(0) != 0 || f.arg(1) != 0 || f.arg(2) != 0x7fff || f.arg(3) != 0)
        f.reject("semaphore creation requires (null, 0, 32767, null)");
    const auto word = m.mutexes->create_semaphore(m.ram, m.environment.input.thread_id, row.pc, row.save, row.cell);
    if (!word) f.reject("semaphore issuance refused");
    f.set_result(*word);
}

} // namespace whole
