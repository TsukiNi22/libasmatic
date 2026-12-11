/**************************************************************\

 ██╗  ██╗ █████╗ ██████╗ ████████╗ █████╗ ███╗   ██╗██╗ █████╗
 ╚██╗██╔╝██╔══██╗██╔══██╗╚══██╔══╝██╔══██╗████╗  ██║██║██╔══██╗
  ╚███╔╝ ███████║██████╔╝   ██║   ███████║██╔██╗ ██║██║███████║
  ██╔██╗ ██╔══██║██╔══██╗   ██║   ██╔══██║██║╚██╗██║██║██╔══██║
 ██╔╝ ██╗██║  ██║██║  ██║   ██║   ██║  ██║██║ ╚████║██║██║  ██║
 ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═══╝╚═╝╚═╝  ╚═╝

Edition:
##  @date 11/12/2026 by @author Tsukini

File Name:
##  @file std.cpp

File Description:
##  Compile test (ctest AsmaticH.BeforeTheStandardHeaders, -fsyntax-only):
##  asmatic.h with every section, then every header of the C++ standard library,
##  the defines of the sections must not break them
\**************************************************************/

#include <asmatic.h> // nothing defined: every section

/* C++ standard library */
#include <condition_variable>
#include <initializer_list>
#include <scoped_allocator>
#include <memory_resource>
#include <source_location>
#include <unordered_map>
#include <unordered_set>
#include <forward_list>
#include <shared_mutex>
#include <system_error>
#include <string_view>
#include <type_traits>
#include <filesystem>
#include <functional>
#include <stop_token>
#include <algorithm>
#include <exception>
#include <stdexcept>
#include <streambuf>
#include <typeindex>
#include <charconv>
#include <concepts>
#include <iostream>
#include <iterator>
#include <optional>
#include <typeinfo>
#include <valarray>
#include <compare>
#include <complex>
#include <fstream>
#include <iomanip>
#include <istream>
#include <numbers>
#include <numeric>
#include <ostream>
#include <sstream>
#include <utility>
#include <variant>
#include <version>
#include <atomic>
#include <bitset>
#include <chrono>
#include <format>
#include <future>
#include <limits>
#include <locale>
#include <memory>
#include <random>
#include <ranges>
#include <string>
#include <thread>
#include <vector>
#include <array>
#include <deque>
#include <mutex>
#include <queue>
#include <ratio>
#include <regex>
#include <stack>
#include <tuple>
#include <list>
#include <span>
#include <any>
#include <bit>
#include <ios>
#include <map>
#include <new>
#include <set>

/* C library (same declarations as strlen / exit of asmatic.h) */
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cstdio>

// the libc and libasmatic declarations of strlen are the same function
static_assert(noexcept(strlen("")), "strlen: same exception specifier as the libc");
