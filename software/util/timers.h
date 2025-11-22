#pragma once
#include <chrono>
#include <string>
#include <iostream>
class ScopedTimer {
    using clock = std::chrono::high_resolution_clock;
    clock::time_point start_;
    std::string name_;
public:
    ScopedTimer(const std::string &name): start_(clock::now()), name_(name){}
    ~ScopedTimer(){ 
        auto dur = std::chrono::duration_cast<std::chrono::microseconds>(clock::now()-start_).count();
        std::cout << "[TIMER] " << name_ << ": " << dur << " us\n";
    }
};
