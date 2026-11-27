#pragma once

#include <cstddef>
#include <cstring>
#include <optional>
#include <string>
#include <string_view>
#include <variant>
#include <msdk/diagnostic.hpp>

namespace msdk {

enum class Type { integer, real, string, datetime, text };

/** A civil date and time, interpreted without a time zone. */
struct DateTime {
  unsigned year, month, day;
  unsigned hour = 0, minute = 0, second = 0, microsecond = 0;

  bool valid() const noexcept {
    constexpr unsigned month_days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (year == 0 || year > 9999 || month < 1 || month > 12 || day < 1 ||
        hour > 23 || minute > 59 || second > 59 || microsecond > 999999)
      return false;
    const bool leap = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
    return day <= month_days[month - 1] + (month == 2 && leap);
  }
};

/** Read-only session metadata borrowed for the duration of a scalar call. */
class Session {
 public:
  explicit Session(std::optional<std::string_view> time_zone = std::nullopt) noexcept
      : time_zone_(time_zone) {}
  std::optional<std::string_view> time_zone() const noexcept { return time_zone_; }

 private:
  std::optional<std::string_view> time_zone_;
};

/** Borrowed SQL arguments. String views expire when the callback returns. */
class Arguments {
 public:
  using WarningSink = bool (*)(const Error &) noexcept;

  Arguments(char *const *values, const unsigned long *lengths, std::size_t count,
            const Type *types = nullptr, Session session = Session{},
            WarningSink warning_sink = nullptr)
      : values_(values), lengths_(lengths), count_(count), types_(types),
        session_(session), warning_sink_(warning_sink) {}
  std::size_t size() const noexcept { return count_; }
  Session session() const noexcept { return session_; }
  std::optional<long long> integer(std::size_t i) const { return number<long long>(i, Type::integer); }
  std::optional<DateTime> datetime(std::size_t i) const { return number<DateTime>(i, Type::datetime); }
  std::optional<double> real(std::size_t i) const { return number<double>(i, Type::real); }
  std::optional<std::string_view> string(std::size_t i) const {
    if (!has(i, Type::string)) return std::nullopt;
    return std::string_view(values_[i], lengths_[i]);
  }
  /** UTF-8 bytes for a TEXT argument, valid until the callback returns. */
  std::optional<std::string_view> text(std::size_t i) const {
    if (!has(i, Type::text)) return std::nullopt;
    return std::string_view(values_[i], lengths_[i]);
  }

  /** Submit a warning to the current SQL statement when enabled. */
  bool warn(std::string_view message) const noexcept {
    if (!warning_sink_ || message.empty()) return false;
    return warning_sink_(Error(message));
  }

 private:
  bool has(std::size_t i, Type type) const {
    return i < count_ && types_ && types_[i] == type && values_[i];
  }

  template<class T> std::optional<T> number(std::size_t i, Type type) const {
    if (!has(i, type)) return std::nullopt;
    T value;
    std::memcpy(&value, values_[i], sizeof value);
    return value;
  }

  char *const *values_;
  const unsigned long *lengths_;
  std::size_t count_;
  const Type *types_;
  Session session_;
  WarningSink warning_sink_;
};

/** A result matching the declared SQL type, SQL NULL, or an evaluation error. */
using Result = std::variant<std::monostate, long long, double, std::string, DateTime, bool, Error>;

}  // namespace msdk
