// Copyright (c) Borislav Stanimirov
// SPDX-License-Identifier: MIT
//
#include <doctest/doctest.h>

#include <string>

#include <itlib/strutil.hpp>

TEST_SUITE_BEGIN("strutil");

using namespace itlib;

TEST_CASE("make_string_view")
{
    const char* x = "0123456789";
    auto s = make_string_view(x, x + 3);
    CHECK(s == "012");

    s = make_string_view(x + 2, x + 8);
    CHECK(s == "234567");

    s = make_string_view(s.begin() + 1, s.end() - 2);
    CHECK(s == "345");

    auto e = make_string_view(s.begin(), s.begin());
    CHECK(e.empty());

    e = make_string_view(s.end(), s.end());
    CHECK(e.empty());
}

TEST_CASE("starts/ends_with")
{
    std::string_view x = "start_123_end";
    CHECK(starts_with(x, ""));
    CHECK(starts_with(x, "s"));
    CHECK(starts_with(x, "start"));
    CHECK(starts_with(x, x));
    CHECK(!starts_with(x, "tart"));
    CHECK(!starts_with(x, "t"));
    CHECK(!starts_with(x, "start_123_enz"));
    CHECK(!starts_with(x, "start_123_endd"));

    CHECK(ends_with(x, ""));
    CHECK(ends_with(x, "d"));
    CHECK(ends_with(x, "end"));
    CHECK(ends_with(x, x));
    CHECK(!ends_with(x, "en"));
    CHECK(!ends_with(x, "start_123_endz"));
    CHECK(!ends_with(x, "start_123_enddd"));
    CHECK(!ends_with(x, "atart_123_end"));
}

TEST_CASE("contains")
{
    std::string_view x = "start_123_end";
    CHECK(contains(x, ""));
    CHECK(contains(x, "start"));
    CHECK(contains(x, "123"));
    CHECK(contains(x, x));
    CHECK(contains(x, '1'));
    CHECK(!contains(x, "missing"));
    CHECK(!contains(x, 'z'));
    CHECK(contains(std::string_view{}, ""));
    CHECK(!contains(std::string_view{}, 'a'));
}

TEST_CASE("trim")
{
    CHECK(trim(" \tvalue\r\n") == "value");
    CHECK(trim("value") == "value");
    CHECK(trim("  inner space  ") == "inner space");
    CHECK(trim("").empty());
    CHECK(trim(" \t\n\r\f\v").empty());

    std::string text = " \tfrom std::string \r\n";
    const auto view = trim(text);
    CHECK(view == "from std::string");
    CHECK(view.data() == text.data() + 2);
}

TEST_CASE("remove_prefix/suffix_all")
{
    std::string_view x = "stst_endend";
    CHECK(remove_prefix_all(x, "st") == "_endend");
    CHECK(remove_suffix_all(x, "end") == "stst_");
    CHECK(remove_prefix_all(x, "zz") == x);
    CHECK(remove_suffix_all(x, "zz") == x);
    CHECK(remove_prefix_all(x, "") == x);
    CHECK(remove_suffix_all(x, "") == x);

    CHECK(remove_prefix_all("aaa", "a").empty());
    CHECK(remove_suffix_all("aaa", "a").empty());

    CHECK(remove_prefix_all("aaa", "aa") == "a");
    CHECK(remove_suffix_all("aaa", "aa") == "a");
}
