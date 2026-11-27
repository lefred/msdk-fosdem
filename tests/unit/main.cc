#include "fosdem.hpp"


int main() {
  const auto result = extension::fosdem(msdk::Arguments(nullptr, nullptr, 0));
  const auto *value = std::get_if<std::string>(&result);
  return !value || *value != "Hello from mSDK!";
}

