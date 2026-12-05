#pragma once
#include <string>

class LesiExcept : public std::exception {
public:
    explicit LesiExcept(const std::string& msg): _msg(msg) {}
    virtual ~LesiExcept() = default;

    const char* what() const noexcept override;
        
protected:
    std::string _msg{};
};