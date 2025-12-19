#include <iostream>
#include <vector>
#include <memory>
#include <chrono>
#include <format>
#include <ranges>
#include <span>

// 简单的C++23功能测试
int main() {
    log("=== C++23 功能测试开始 ===");
    
    // 测试1: std::format (C++23)
    try {
        auto now = std::chrono::system_clock::now();
        auto time_t = std::chrono::system_clock::to_time_t(now);
        auto* timeinfo = std::localtime(&time_t);
        
        std::string formatted_time = std::format("当前时间: {:%Y-%m-%d %H:%M:%S}", *timeinfo);
        std::cout << formatted_time << std::endl;
        log("✓ std::format 测试通过");
    } catch (const std::exception& e) {
        std::cout << "std::format 错误: " << e.what() << std::endl;
    }
    
    // 测试2: std::span (C++20)
    std::vector<int> numbers = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    std::span<const int> span_test(numbers);
    
    std::cout << "std::span 测试: ";
    for (const auto& num : span_test) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
    log("✓ std::span 测试通过");
    
    // 测试3: 范围基础for循环
    std::cout << "范围for循环测试: ";
    for (const auto& num : std::views::iota(1, 6)) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
    log("✓ 范围for循环测试通过");
    
    // 测试4: 智能指针和RAII
    auto resource = std::make_unique<int[]>(5);
    for (int i = 0; i < 5; ++i) {
        resource[i] = i * i;
    }
    
    std::cout << "智能指针测试: ";
    for (int i = 0; i < 5; ++i) {
        std::cout << resource[i] << " ";
    }
    std::cout << std::endl;
    log("✓ 智能指针测试通过");
    
    log("=== C++23 功能测试完成 ===");
    return 0;
}
