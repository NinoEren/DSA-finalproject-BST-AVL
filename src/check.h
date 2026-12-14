#pragma once
#include <string>

struct CheckResult{
    bool ok = true;
    std::string msg;
    explicit operator bool() const {return ok;}
};

namespace check_detail{
    inline CheckResult fail(std::string m){return CheckResult{false, std::move(m)};}
}

