#pragma once
#include <source_location>
#include <stdexcept>
#include <string>

class LesiExcept : public std::exception {
public:
    LesiExcept(
        const std::string& msg, 
        const std::source_location location = std::source_location::current()
    );

    virtual ~LesiExcept() = default;

    const char* what() const noexcept override;
        
protected:
    std::string _msg{};
};
