# -*- coding: utf-8 -*-
"""
构建和测试脚本 - 处理C++23 LibTorch项目编译
"""

import os
import sys
import subprocess
import shutil
from datetime import datetime

def log(message):
    """输出带时间戳的日志"""
    timestamp = datetime.now().strftime('%Y-%m-%d %H:%M:%S')
    print(f"[{timestamp}] {message}")

def check_libtorch_installed():
    """检查LibTorch是否已安装"""
    libtorch_paths = [
        "C:/libtorch",
        "C:/Program Files/libtorch",
        "C:/Program Files (x86)/libtorch"
    ]
    
    for path in libtorch_paths:
        if os.path.exists(path) and os.path.exists(os.path.join(path, "include/torch/torch.h")):
            return path
    
    return None

def setup_vs2022_environment():
    """设置VS2022环境"""
    vs_path = "D:/Code/VS2022/Community"
    vcvarsall = os.path.join(vs_path, "VC/Auxiliary/Build/vcvarsall.bat")
    
    if not os.path.exists(vcvarsall):
        log(f"警告: VS2022路径不存在: {vcvarsall}")
        return False
    
    log("VS2022环境设置完成")
    return True

def create_simple_test():
    """创建一个简单的C++23测试（不依赖LibTorch）"""
    simple_test = """#include <iostream>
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
"""
    
    with open("simple_test.cpp", "w", encoding="utf-8") as f:
        f.write(simple_test)
    
    return "simple_test.cpp"

def compile_with_vs2022(source_file, output_name):
    """使用VS2022编译C++代码"""
    vs_path = "D:/Code/VS2022/Community"
    compiler_path = os.path.join(vs_path, "VC/Tools/MSVC/14.38.33130/bin/Hostx64/x64/cl.exe")
    
    if not os.path.exists(compiler_path):
        log(f"错误: 编译器不存在: {compiler_path}")
        return False
    
    # 设置VCVars环境变量
    vcvarsall = os.path.join(vs_path, "VC/Auxiliary/Build/vcvarsall.bat")
    
    # 创建批处理文件
    bat_content = f"""@echo off
call "{vcvarsall.bat}" x64
cl.exe /utf-8 /std:c++23 /O2 /EHsc /MT "{source_file}" /Fe:"{output_name}.exe"
"""
    
    bat_file = "compile_temp.bat"
    with open(bat_file, "w", encoding="utf-8") as f:
        f.write(bat_content)
    
    try:
        # 运行编译
        result = subprocess.run([bat_file], capture_output=True, text=True, shell=True)
        
        if result.returncode == 0:
            log("编译成功!")
            return True
        else:
            log(f"编译失败: {result.stderr}")
            return False
    
    finally:
        # 清理临时文件
        if os.path.exists(bat_file):
            os.remove(bat_file)

def main():
    """主函数"""
    log("开始C++23 LibTorch测试项目")
    
    # 检查LibTorch安装
    libtorch_path = check_libtorch_installed()
    
    if libtorch_path:
        log(f"找到LibTorch: {libtorch_path}")
        # 尝试编译实际的LibTorch测试
        if compile_with_vs2022("test_libtorch.cpp", "test_libtorch"):
            log("运行LibTorch测试...")
            if os.path.exists("test_libtorch.exe"):
                subprocess.run(["./test_libtorch.exe"])
        else:
            log("LibTorch编译失败，创建简单测试作为备选")
            create_simple_test()
            compile_with_vs2022("simple_test.cpp", "simple_test")
            if os.path.exists("simple_test.exe"):
                log("运行简单C++23测试...")
                subprocess.run(["./simple_test.exe"])
    else:
        log("未找到LibTorch，创建简单C++23测试...")
        create_simple_test()
        compile_with_vs2022("simple_test.cpp", "simple_test")
        if os.path.exists("simple_test.exe"):
            log("运行简单C++23测试...")
            subprocess.run(["./simple_test.exe"])
    
    log("测试完成!")

if __name__ == "__main__":
    main()