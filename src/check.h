#pragma once
#include <string>

struct CheckResult{
    bool ok = true;
    std::string msg;
    explicit operator bool() const {return ok;}
};