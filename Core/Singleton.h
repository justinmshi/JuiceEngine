#pragma once

#include <memory>

#define DEFINE_SINGLETON(name) class name final: public Singleton<name> {\
  friend Singleton<name>;\
\
private:\
  name() = default;
#define END_DEFINE_SINGLETON };

template<typename T>
class Service;

template<typename T>
class Singleton {
  friend T;
  friend Service<T>;

public:
  static T* instance() {
    return mInstance.get();
  }

  static void initInstance() {
    if (mInstance)
      return;

    mInstance = std::unique_ptr<T>(new T);
    static_cast<Singleton*>(mInstance.get())->init();
  }

private:
  inline static std::unique_ptr<T> mInstance;

  Singleton() = default;

  virtual void init() {}
};
