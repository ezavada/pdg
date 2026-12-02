#ifndef PDG_MACOS_INPUT_MODIFIERS_H_INCLUDED
#define PDG_MACOS_INPUT_MODIFIERS_H_INCLUDED

namespace pdg {
// NSEvent flags are authoritative even when injected shortcuts do not update
// the session-wide keyboard state or send separate flagsChanged events.
// Keep known left/right keys; use the left key only when the side is unknown.
template<class IsDown, class Send>
void reconcileMacModifiers(unsigned modifiers, int changedKey, IsDown isDown, Send send) {
    const struct { int left, right; unsigned mask; } families[] = {
        {56, 60, 1}, {59, 62, 2}, {58, 61, 4}, {55, 54, 8}
    };
    for (const auto& family : families) {
        bool left = isDown(family.left), right = isDown(family.right);
        if (changedKey == family.left || changedKey == family.right) {
            // flagsChanged reports transitions. The family flag stays set when
            // one side is released while the other side remains held.
            const bool down = (modifiers & family.mask) && !isDown(changedKey);
            send(changedKey, down);
            if (changedKey == family.left) left = down;
            else right = down;
        }
        if (!(modifiers & family.mask)) {
            if (left) send(family.left, false);
            if (right) send(family.right, false);
        } else if (!left && !right) {
            send(family.left, true);
        }
    }
}
}
#endif
