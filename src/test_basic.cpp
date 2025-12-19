#include <iostream>
#include <exception>
#include <fstream>
#include <chrono>

// 错误日志函数
void logError(const std::string& message) {
    try {
        std::ofstream logFile("basic_test_log.txt", std::ios::app);
        if (logFile.is_open()) {
            auto now = std::chrono::system_clock::now();
            auto time_t_now = std::chrono::system_clock::to_time_t(now);
            logFile << "[" << time_t_now << "] " 
                    << message << std::endl;
            logFile.close();
        }
        std::cerr << message << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "日志记录错误: " << e.what() << std::endl;
    } catch (...) {
        std::cerr << "日志记录未知错误" << std::endl;
    }
}

int main() {
    try {
        // 开始日志记录
        logError("=== 基础程序启动 ===");
        
        std::cout << "=== 基础C++测试 ===" << std::endl;
        logError("输出测试 - 程序启动");
        
        // 测试基本数学运算
        int a = 10, b = 20;
        int sum = a + b;
        std::cout << "基本运算测试: " << a << " + " << b << " = " << sum << std::endl;
        logError("基本运算测试成功: " + std::to_string(sum));
        
        // 测试STL容器
        std::vector<int> numbers = {1, 2, 3, 4, 5};
        std::cout << "STL测试 - 向量大小: " << numbers.size() << std::endl;
        logError("STL测试成功");
        
        // 测试字符串操作
        std::string test_str = "Hello, World!";
        std::cout << "字符串测试: " << test_str << std::endl;
        logError("字符串测试成功");
        
        std::cout << "基础测试完成!" << std::endl;
        logError("基础测试完成");
        
        return 0;
    } catch (const std::exception& e) {
        logError(std::string("异常捕获: ") + e.what());
        std::cerr << "错误: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        logError("未知异常");
        std::cerr << "未知错误" << std::endl;
        return 1;
    }
}