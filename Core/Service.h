#pragma once

#include "Singleton.h"
#include "Updatable.h"

#define DEFINE_SERVICE(name) class name##Service final: public Service<name##Service> {\
  friend Singleton<name##Service>;\
\
private:\
  name##Service() = default;
#define END_DEFINE_SERVICE };

template<typename T>
class Service: public Singleton<T>, public Updatable {
  friend T;

private:
  Service() = default;
};
