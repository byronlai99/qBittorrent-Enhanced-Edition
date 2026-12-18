// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include <algorithm>
#include <cstdint>

namespace SmartFileSelection
{
    // Preserve excluded files and existing priority levels of retained files.
    template <typename Priorities, typename SizeAt, typename Priority>
    void apply(Priorities &priorities, SizeAt sizeAt, Priority ignored, int percent)
    {
        if (priorities.size() <= 1)
            return;
        percent = std::clamp(percent, 1, 100);
        std::int64_t largest = 0;
        for (int i = 0; i < priorities.size(); ++i)
            if (priorities[i] > ignored)
                largest = std::max(largest, static_cast<std::int64_t>(sizeAt(i)));
        if (largest <= 0)
            return;
        // Integer ceiling, without overflowing for large files.
        const auto threshold = (largest / 100) * percent
            + ((largest % 100) * percent + 99) / 100;
        for (int i = 0; i < priorities.size(); ++i)
            if (sizeAt(i) < threshold)
                priorities[i] = ignored;
    }
}
