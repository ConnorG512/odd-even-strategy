#include <algorithm>
#include <cassert>
#include <memory>
#include <print>
#include <ranges>
#include <span>
#include <vector>

namespace
{
class Strategy
{
public:
  virtual ~Strategy() = default;
  virtual void doAlgorithm(std::span<int> numbers) const = 0;
};

class EvenNumbers : public Strategy
{
  void doAlgorithm(std::span<int> numbers) const override
  {
    auto even_numbers = numbers | std::views::filter([](const int n) { return n % 2 == 0; });
    std::ranges::for_each(even_numbers, [](const int n) { std::println("{}", n); });
  }
};

class OddNumbers : public Strategy
{
  void doAlgorithm(std::span<int> numbers) const override
  {
    auto odd_numbers = numbers | std::views::filter([](const int n) { return n % 2 != 0; });
    std::ranges::for_each(odd_numbers, [](const int n) { std::println("{}", n); });
  }
};

class Context
{
public:
  explicit Context(std::unique_ptr<Strategy>&& strategy = {}) : strategy_(std::move(strategy)) {}
  void setStrategy(std::unique_ptr<Strategy>&& strategy) { strategy_ = std::move(strategy); }
  void doStrategy(std::span<int> numbers) const
  {
    assert(strategy_ != nullptr);
    strategy_->doAlgorithm(numbers);
  }

private:
  std::unique_ptr<Strategy> strategy_{nullptr};
};
} // namespace

int main()
{
  std::vector<int> numbers{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20};

  Context strat_context{std::make_unique<EvenNumbers>()};
  strat_context.doStrategy(numbers);
  strat_context.setStrategy(std::make_unique<OddNumbers>());
  strat_context.doStrategy(numbers);

  return 0;
}

// output:
/*
2
4
6
8
10
12
14
16
18
20
1
3
5
7
9
11
13
15
17
19
*/
