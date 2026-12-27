#pragma once

#include <cstdint>

namespace game {

// call: addr::kMainPollCall or addr::kWarningPollCall
uintptr_t PollTarget(uintptr_t call); // 0 if it is no longer a call
uintptr_t PollHook(uintptr_t call);
void HookPoll(uintptr_t call);

} // namespace game
