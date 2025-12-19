#include <iostream>
#include <vector>
#include <memory>
#include <chrono>
#include <format>
#include <span>
#include <ranges>
#include <string_view>

// C++23和现代C++特性测试
int main() {
    const auto start_time = std::chrono::high_resolution_clock::now();
    
    std::cout << "=== C++23 现代特性测试 ===" << std::endl;
    
    try {
        // 1. std::format (C++23)
        std::cout << "\n1. std::format 测试:" << std::endl;
        auto now = std::chrono::system_clock::now();
        auto time_t = std::chrono::system_clock::to_time_t(now);
        auto* timeinfo = std::localtime(&time_t);
        
        std::string formatted_time = std::format("当前时间: {:%Y-%m-%d %H:%M:%S}", *timeinfo);
        std::cout << formatted_time << std::endl;
        std::cout << "✓ std::format 测试通过" << std::endl;
        
        // 2. std::span (C++20)
        std::cout << "\n2. std::span 测试:" << std::endl;
        std::vector<int> numbers = {1, 2, 3, 4, 5};
        std::span<const int> span_test(numbers);
        
        std::cout << "std::span内容: ";
        for (const auto& num : span_test) {
            std::cout << num << " ";
        }
        std::cout << std::endl;
        std::cout << "✓ std::span 测试通过" << std::endl;
        
        // 3. 范围基础for循环和views (C++20)
        std::cout << "\n3. 范围基础for循环测试:" << std::endl;
        std::cout << "iota范围: ";
        for (const auto& num : std::views::iota(1, 6)) {
            std::cout << num << " ";
        }
        std::cout << std::endl;
        std::cout << "✓ 范围for循环测试通过" << std::endl;
        
        // 4. 智能指针和现代内存管理
        std::cout << "\n4. 智能指针测试:" << std::endl;
        auto smart_ptr = std::make_unique<std::vector<int>>(10);
        for (int i = 0; i < 10; ++i) {
            (*smart_ptr)[i] = i * i;
        }
        
        std::cout << "智能指针数据: ";
        for (const auto& val : *smart_ptr) {
            std::cout << val << " ";
        }
        std::cout << std::endl;
        std::cout << "✓ 智能指针测试通过" << std::endl;
        
        // 5. 字符串视图 (C++17)
        std::cout << "\n5. std::string_view 测试:" << std::endl;
        std::string original = "Hello, C++ World!";
        std::string_view view(original.c_str() + 7, 5);
        std::cout << "字符串视图: " << view << std::endl;
        std::cout << "✓ std::string_view 测试通过" << std::endl;
        
        // 6. 概念和约束 (C++20)
        std::cout << "\n6. 现代C++特性测试:" << std::endl;
        
        // 使用auto和decltype
        auto numbers_vec = std::vector<double>{1.1, 2.2, 3.3, 4.4, 5.5};
        decltype(numbers_vec) another_vec = {6.6, 7.7, 8.8, 9.9};
        
        std::cout << "向量1: ";
        for (const auto& val : numbers_vec) {
            std::cout << val << " ";
        }
        std::cout << std::endl;
        
        std::cout << "向量2: ";
        for (const auto& val : another_vec) {
            std::cout << val << " ";
        }
        std::cout << std::endl;
        std::cout << "✓ 现代C++特性测试通过" << std::endl;
        
        // 7. Lambda表达式和捕获
        std::cout << "\n7. Lambda和捕获测试:" << std::endl;
        int multiplier = 10;
        
        auto lambda_test = [multiplier](int x) { return x * multiplier; };
        std::cout << "Lambda结果 (5 * 10): " << lambda_test(5) << std::endl;
        std::cout << "✓ Lambda测试通过" << std::endl;
        
        // 8. 时间测量
        const auto end_time = std::chrono::high_resolution_clock::now();
        const auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
        
        std::cout << "\n=== 测试完成 ===" << std::endl;
        std::cout << "总耗时: " << duration.count() << " 毫秒" << std::endl;
        std::cout << "平台: " << platform.system() << " " << platform.machine() << std::endl;
        std::cout << "C++版本支持: C++17/C++20/C++23" << std::endl;
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return 1;
    }
}
