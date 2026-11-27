#pragma once

#include <cstddef>
#include <string_view>

namespace msdk::tables {

// Check the UTF-8 character count before sending a value to a native field.
inline bool fits_varchar(std::string_view text, std::size_t maximum) noexcept {
  for (std::size_t offset = 0; offset < text.size();) {
    if (maximum == 0) return false;
    --maximum;
    const auto first = static_cast<unsigned char>(text[offset++]);
    if (first < 0x80) continue;
    if (first < 0xc2 || first > 0xf4) return false;
    const unsigned trailing = first < 0xe0 ? 1 : first < 0xf0 ? 2 : 3;
    if (text.size() - offset < trailing) return false;
    const auto second = static_cast<unsigned char>(text[offset]);
    if ((first == 0xe0 && second < 0xa0) || (first == 0xed && second >= 0xa0) ||
        (first == 0xf0 && second < 0x90) || (first == 0xf4 && second >= 0x90)) return false;
    for (unsigned i = 0; i < trailing; ++i) {
      if ((static_cast<unsigned char>(text[offset++]) & 0xc0) != 0x80) return false;
    }
  }
  return true;
}

}  // namespace msdk::tables
