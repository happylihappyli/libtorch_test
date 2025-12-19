#include <iostream>
#include <chrono>
#include <fstream>

// 错误日志函数
void logError(const std::string& message) {
    try {
        std::ofstream logFile("output_log.txt", std::ios::app);
        if (logFile.is_open()) {
            auto now = std::chrono::system_clock::now();
            auto time_t_now = std::chrono::system_clock::to_time_t(now);
            logFile << "[" << time_t_now << "] " 
                    << message << std::endl;
            logFile.close();
        }
        std::cerr << "ERROR: " << message << std::endl;
        std::cout << "LOG: " << message << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "日志记录错误: " << e.what() << std::endl;
    } catch (...) {
        std::cerr << "日志记录未知错误" << std::endl;
    }
}

int main() {
    try {
        logError("=== 测试程序启动 ===");
        std::cout << "=== 基本控制台输出测试 ===" << std::endl;
        logError("输出测试 - 基本功能");
        
        // 简单的数值计算
        int a = 5;
        int b = 3;
        int sum = a + b;
        
        std::cout << "a + b = " << sum << std::endl;
        logError("计算测试 - " + std::to_string(a) + " + " + std::to_string(b) + " = " + std::to_string(sum));
        
        std::cout << "测试完成!" << std::endl;
        logError("测试完成");
        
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