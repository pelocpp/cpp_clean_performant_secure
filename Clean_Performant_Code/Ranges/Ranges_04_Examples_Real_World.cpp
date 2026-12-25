// ===========================================================================
// Ranges_04_Examples_Real_World.cpp
// ===========================================================================

#include <cstddef>
#include <list>
#include <numeric>
#include <print>
#include <ranges>
#include <vector>
#include <sstream>
#include <vector>
#include <algorithm>
#include <functional>
#include <ranges>
#include <string>
#include <utility>

namespace
{
    struct Book
    {
        std::string m_title;
        std::string m_author;
        int m_year;
        double m_price;
    };

    std::list<Book> books
    {
        Book{ "C", "Dennis Ritchie", 1972, 11.99 } ,
        Book{ "Java", "James Gosling", 1995, 19.99 },
        Book{ "C++", "Bjarne Stroustrup", 1985, 20.00 },
        Book{ "C#", "Anders Hejlsberg", 2000, 29.99 }
    };

    void example_01_filterMapReduce_01()
    {
        // demonstrating 'Filter-Map-Reduce' Pattern
        auto titles = books
            | std::ranges::views::filter([](auto&& b) { return b.m_year >= 1990; })  // filter books which appeared 1990 or later
            | std::ranges::views::transform([](auto&& b) -> const std::string& { return b.m_title; });     // extract book title

        // reduce to result string, e.g. comma seperated list
        auto result = std::accumulate(
            std::begin(titles),
            std::end(titles),
            std::string{},
            [](const std::string& a, auto&& b) {
                std::stringstream oss;
                if (a.empty()) {
                    oss << b;
                }
                else {
                    oss << a << ", " << b;
                }
                return oss.str();
            }
        );

        std::println("Result: {}", result);
    }

    void example_01_filterMapReduce_02()
    {
        // demonstrating 'Filter-Map-Reduce' Pattern
        auto titles = books
            | std::ranges::views::filter([](auto&& b) { return b.m_year >= 1990; })  // filter books which appeared 1990 or later
            | std::ranges::views::transform(&Book::m_title);                         // map to book title

        // reduce to result string using std::ranges::fold_left
        auto result = std::ranges::fold_left(
            titles,
            std::string{},
            [](std::string s, const std::string& title) {
                if (!s.empty()) {
                    s += ", ";
                }
                s += title;
                return s;
            }
        );

        std::println("Result: {}", result);
    }

    void example_01_filterMapReduce_03()
    {
        // demonstrating 'Filter-Map-Reduce' Pattern in one step
        auto titles = books
            | std::ranges::views::filter([](auto&& b) { return b.m_year >= 1990; })  // filter books which appeared 1990 or later
            | std::ranges::views::transform(&Book::m_title)                          // map to book title
            | std::views::join_with(std::string_view{ ", " })
            | std::ranges::to<std::string>();

        std::println("Result: {}", titles);
    }
    
    void example_01_filterMapReduce()
    {
        example_01_filterMapReduce_01();
        example_01_filterMapReduce_02();
        example_01_filterMapReduce_03();
    }

    void xxxx()
    {
        auto digits = std::vector<std::uint8_t>{ 1, 1, 1, 0 };

        // [0, 1, 2, 3, 4, 5, 6, 7, ...]
        auto rangeInts = std::ranges::views::iota(0, std::ranges::distance(digits));

        // [1, 2, 4, 8, 16, 32, 64, 128, ...]
        auto r_pow = rangeInts | std::ranges::views::transform([](int x) {
            return 1 << x; }
        );

        // reverse range
        auto rangeReverse = digits | std::ranges::views::reverse;

        // only in classical STL-notation possible -  // e.g. 0*1 + 1*2 + 1*4 + 1*8 = 14
        auto value = std::inner_product(
            std::begin(rangeReverse),
            std::end(rangeReverse),
            std::begin(r_pow),
            0
        );

        std::println("Value: {}", value);
    }

    int binaryToDecimal(const std::vector<std::uint8_t>& digits) {

        std::println("> Input:          {}", digits);

        // reverse the digits, so that the first one belongs to 2^0
        auto reversed = digits | std::views::reverse;
        std::println("> Input reversed: {}", reversed);

        // generate the exponents 0, 1, 2, 3, 4, 5, 6, 7, ...
        auto exponents = std::views::iota(0, static_cast<int>(digits.size()));
        std::println("> Exponents :     {}", exponents);

        // turn the exponents into powers of two: 1, 2, 4, 8, 16, 32, 64, 128, ...
        auto powers = exponents
            | std::views::transform([](int e) { return 1 << e; });
        std::println("> Powers of 2:    {}", powers);

        // multiply element by element ...
        auto products = std::views::zip_transform(std::multiplies{}, reversed, powers);
        std::println("> Multiplies:     {}", products);

        //    ... and add up the products
        return std::ranges::fold_left(products, 0, std::plus{});
    }

    void example_02_binaryToDecimalConversion()
    {
        const std::vector<std::uint8_t> binary{ 1, 1, 1, 0 };
        std::println("Binary values:    {}", binary);

        auto decimal{ binaryToDecimal(binary) };
        std::println("Decimal: {}", decimal);
    }
}

void ranges_examples_real_world()
{
  //  example_01_filterMapReduce();
    example_02_binaryToDecimalConversion();
}

// ===========================================================================
// End-of-File
// ===========================================================================
