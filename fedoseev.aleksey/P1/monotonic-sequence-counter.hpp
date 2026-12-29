#ifndef MONOTONIC_SEQUENCE_COUNTER_HPP
#define MONOTONIC_SEQUENCE_COUNTER_HPP

#include <cstddef>

namespace fedoseev
{
  class MonotonicSequenceCounter
  {
  public:
    MonotonicSequenceCounter();
    void operator()(int next);
    size_t operator()() const;

  private:
    int previous_;
    size_t count_;
    size_t result_;
  };
}

#endif
