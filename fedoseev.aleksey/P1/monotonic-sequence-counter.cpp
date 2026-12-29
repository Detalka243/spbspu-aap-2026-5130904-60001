#include "monotonic-sequence-counter.hpp"

fedoseev::MonotonicSequenceCounter::MonotonicSequenceCounter():
  previous_(0),
  count_(0),
  result_(0)
{}

void fedoseev::MonotonicSequenceCounter::operator()(int next)
{
  if (count_ != 0 && next >= previous_)
  {
    ++count_;
  }
  else
  {
    count_ = 1;
  }
  if (count_ > result_)
  {
    result_ = count_;
  }
  previous_ = next;
}

size_t fedoseev::MonotonicSequenceCounter::operator()() const
{
  return result_;
}
