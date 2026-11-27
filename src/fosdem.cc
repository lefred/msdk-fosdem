#include "fosdem.hpp"
#include <msdk/variables.hpp>


namespace extension {

msdk::Result fosdem(const msdk::Arguments &) {
  // increase the calls counter
  msdk::status::calls_total::increment();
  return std::string("Hello from mSDK!");
}

}  // namespace extension

