// SPDX-License-Identifier: MPL-2.0
#ifndef GAUGES_FALLBACK_HPP
#define GAUGES_FALLBACK_HPP
#include "defs.hpp"

namespace gauges {
// A failed DME identification is not a response from the other ECUs.
// Select at most one built-in, read-only DID per interval. The original
// definitions loader already omits any group overridden by a user's file.
class Fallback {
public:
    Fallback() : next_(0), start_(0) {}
    int take(const DefinitionSet &defs, uint64_t now) {
        if (now < next_ || !defs.count) return -1;
        for (int i = 0; i < defs.count; ++i) {
            const int slot = (start_ + i) % defs.count;
            const Definition &d = defs.defs[slot];
            if (!d.built_in || (d.ecu != 0x18 && d.ecu != 0x29)) continue;
            int first = 0;
            while (first < slot && !matches(defs.defs[first], d)) ++first;
            if (first != slot) continue;
            start_ = (slot + 1) % defs.count;
            next_ = now + 6000;
            return slot;
        }
        return -1;
    }
    static bool matches(const Definition &d, const Definition &head) {
        return d.built_in && d.ecu == head.ecu && d.did == head.did;
    }
private:
    uint64_t next_;
    int start_;
};
} // namespace gauges
#endif
