#include "equal-sequence-counter.hpp"

fedoseev::EqualSequenceCounter::EqualSequenceCounter():
  previous_(0),
  count_(0),
  result_(0)
{}

void fedoseev::EqualSequenceCounter::operator()(int next)
{
  if (count_ != 0 && previous_ == next)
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

size_t fedoseev::EqualSequenceCounter::operator()() const
{
  return result_;
}
