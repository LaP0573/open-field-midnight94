#pragma once

constexpr int organ_type_words[] = {0, 1, 2, 5};
constexpr int organ_dual_words[] = {0, 10922, 21845, 32767};
constexpr int organ_spin_words[] = {0, 8192, 32767};

// Factory trim is carried inside the TYPE word, not in the visible knob
// value or envelope. Old presets (0/1/2/5) retain exactly their old gain.
constexpr int organ_trim_mark = 0x6000;
inline unsigned organ_trim(int word) {
    return (word & ~31) == organ_trim_mark ? (unsigned(word) >> 3) & 3u : 0u;
}
inline int organ_type(int word) {
    return (word & ~31) == organ_trim_mark ? (word & 7) : word;
}
inline int organ_preserve_trim(int word, int model) {
    return (word & ~31) == organ_trim_mark ? ((word & ~7) | model) : model;
}

inline int organ_next_choice(unsigned lane, int value, unsigned count) {
    const int* words = lane == 0 ? organ_type_words : lane == 3 ? organ_spin_words : organ_dual_words;
    const unsigned size = lane == 3 ? 3 : 4;
    unsigned index = 0;
    while (index < size && words[index] <= value) ++index;
    unsigned next = index + count - 1;
    if (lane != 3) return words[next & 3u];
    // count is capped at 1,000 by the button collector. 1366/4096 gives
    // exact integer division by three over this range.
    next -= 3u * ((next * 1366u) >> 12);
    return words[next];
}

inline unsigned organ_model(int value) {
    switch (organ_type(value)) {
    case 1: return 1;
    case 2: return 2;
    case 5: return 3;
    default: return 0;
    }
}
