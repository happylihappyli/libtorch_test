#include <torch/torch.h>
#include <iostream>
#include <exception>

int main() {
    try {
        std::cout << "=== 最简单的LibTorch测试 ===" << std::endl;
        std::cout << "程序启动成功，没有崩溃!" << std::endl;
        std::cout << "Torch版本宏: " << TORCH_VERSION_MAJOR << "." 
                  << TORCH_VERSION_MINOR << "." << TORCH_VERSION_PATCH << std::endl;
        std::cout << "测试完成!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "异常: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "未知错误" << std::endl;
        return 1;
    }
}