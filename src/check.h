#pragma once
#include <string>
#include <type_traits>
#include <utility>

struct CheckResult{
    bool ok = true;
    std::string msg;
    explicit operator bool() const {return ok;}
};

namespace check_detail{
    inline CheckResult fail(std::string m){return CheckResult{false, std::move(m)};}

    template <class N, class = void>
    struct HasHeight : std::false_type {};
    template <class N>
    struct HasHeight<N, std::void_t<decltype(std::declval<const N&>().height)>>: std::true_type {}; 
}