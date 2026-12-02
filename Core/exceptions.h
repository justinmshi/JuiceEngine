#pragma once

#include <stdexcept>
#include <source_location>

class NotImplementedException final : public std::logic_error {
public:
  NotImplementedException() : std::logic_error(std::source_location::current().function_name()) {}
};
