// SPDX-License-Identifier: MPL-2.0
#include "ExperienceBar.h"

namespace adanos {
extern "C" __declspec(dllexport) unsigned* GetAdanosXpLengthV1() {
    static unsigned length=rows[XpLength].initial;
    return &length;
}

extern "C" __declspec(dllexport) unsigned* GetAdanosXpModeV1() {
    static unsigned mode=rows[XpMode].initial;
    return &mode;
}

extern "C" __declspec(dllexport) const PluginV1* GetAdanosPluginV1() {
    static const PluginV1 api{.tab=XpTab,.draw=[](Frame& frame) {
        const auto& hero=frame.hud.experienceValues();
        if (hero) frame.current=experience::draw(frame.g,frame.options,*hero,
            *GetAdanosXpLengthV1(),*GetAdanosXpModeV1()!=0);
    }};
    return &api;
}
} // namespace adanos
