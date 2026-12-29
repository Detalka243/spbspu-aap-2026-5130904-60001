#include <iostream>

#include "equal-sequence-counter.hpp"
#include "monotonic-sequence-counter.hpp"

int main()
{
  fedoseev::EqualSequenceCounter equal;
  fedoseev::MonotonicSequenceCounter monotonic;

  int element = 0;
  while (std::cin >> element && element != 0)
  {
    equal(element);
    monotonic(element);
  }

  if (!std::cin)
  {
    std::cerr << "Bad input\n";
    return 1;
  }

  std::cout << "Result EQL-SEQ: " << equal() << "\n";
  std::cout << "Result MON-INC: " << monotonic() << "\n";
}
