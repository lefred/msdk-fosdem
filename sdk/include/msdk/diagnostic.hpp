#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <string_view>

namespace msdk {

/** An owned, bounded SQL diagnostic. An empty error keeps native fallback behavior. */
class Error {
 public:
  Error() noexcept = default;
  explicit Error(std::string_view message) noexcept {
    const auto length = std::min(message.size(), message_.size() - 1);
    for (std::size_t i = 0; i < length; ++i) {
      const auto byte = static_cast<unsigned char>(message[i]);
      message_[i] = byte < 32 || byte == 127 ? ' ' : message[i];
    }
  }

  bool has_message() const noexcept { return message_[0] != '\0'; }
  const char *message() const noexcept { return message_.data(); }

 private:
  std::array<char, 192> message_{};
};

}  // namespace msdk
