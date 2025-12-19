#include <torch/torch.h>
#include <iostream>
#include <chrono>

// 简化的LibTorch测试
int main() {
    auto start_time = std::chrono::high_resolution_clock::now();
    
    std::cout << "=== 简化LibTorch测试 ===" << std::endl;
    
    try {
        std::cout << "LibTorch 包含路径测试成功!" << std::endl;
        
        // 结束时间记录
        auto end_time = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
        
        std::cout << "测试完成，耗时: " << duration.count() << " 毫秒" << std::endl;
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return 1;
    }
}