// SPDX-License-Identifier: MPL-2.0
#include "fallback.hpp"
#include <assert.h>
using namespace gauges;
int main() {
    DefinitionSet defs = {};
    Fallback f;
    assert(f.take(defs, 1) == -1);
    assert(definitions_add_built_in(&defs) == 6);
    const int a = f.take(defs, 100);
    assert(a >= 0 && defs.defs[a].ecu == 0x29);
    assert(f.take(defs, 6099) == -1);
    const int b = f.take(defs, 6100);
    const int c = f.take(defs, 12100);
    assert(b >= 0 && c >= 0 && defs.defs[b].ecu == 0x18 && defs.defs[c].ecu == 0x18);
    assert(defs.defs[c].did != defs.defs[b].did);
    assert(f.take(defs, 18100) == a);
    for (int i = 0; i < defs.count; ++i) defs.defs[i].built_in = false;
    assert(f.take(defs, 25000) == -1);
    return 0;
}
