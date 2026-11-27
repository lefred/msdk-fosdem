#pragma once

#include <optional>
#include <type_traits>
#include <utility>
#include <variant>
#include <msdk/diagnostic.hpp>
#include <msdk/function.hpp>

namespace msdk {

/** A typed result, SQL NULL, or an SQL diagnostic for a failed group. */
template<class T>
using AggregateResult = std::variant<std::monostate, T, Error>;
using IntegerResult = AggregateResult<long long>;
using RealResult = AggregateResult<double>;
/** A byte view backed by the aggregate state until the native adapter copies it. */
using StringResult = AggregateResult<std::string_view>;

template<class State, class = void>
inline constexpr bool has_row_add = false;
template<class State>
inline constexpr bool has_row_add<State, std::void_t<
    decltype(std::declval<State &>().add(std::declval<const Arguments &>()))>> = true;

/** Self-contained state for one group. */
template<class State, class T>
class AggregateGroup {
  static_assert(std::is_trivially_copyable_v<State> &&
                    std::is_nothrow_default_constructible_v<State> &&
                    std::is_nothrow_assignable_v<State &, State>,
                "aggregate state must be trivially copyable and safely resettable");
  using StateResult = decltype(std::declval<const State &>().result());
  static_assert(noexcept(std::declval<const State &>().result()) &&
                    (std::is_same_v<StateResult, std::optional<T>> ||
                     std::is_same_v<StateResult, AggregateResult<T>>),
                "aggregate result must return the declared optional or diagnostic-capable type and be noexcept");

 public:
  void reset() noexcept { state_ = State{}; valid_ = true; }
  void add(std::optional<long long> value) noexcept {
    static_assert(noexcept(state_.add(value)), "aggregate add must be noexcept");
    if (valid_) state_.add(value);
  }
  void add(const Arguments &row) noexcept {
    if constexpr (has_row_add<State>) {
      static_assert(noexcept(state_.add(row)), "aggregate add must be noexcept");
      if (valid_) state_.add(row);
    } else {
      add(row.integer(0));
    }
  }
  void invalidate() noexcept { valid_ = false; }
  AggregateResult<T> outcome() const noexcept {
    if (!valid_) return std::monostate{};
    if constexpr (std::is_same_v<StateResult, std::optional<T>>) {
      const auto value = state_.result();
      if (value) return *value;
      return std::monostate{};
    } else {
      return state_.result();
    }
  }
  std::optional<T> result() const noexcept {
    const auto value = outcome();
    if (const auto *number = std::get_if<T>(&value)) return *number;
    return std::nullopt;
  }

 private:
  State state_{};
  bool valid_ = true;
};

template<class State>
using IntegerAggregate = AggregateGroup<State, long long>;

}  // namespace msdk
