# -*- coding: utf-8 -*-
"""
简单的C++23测试脚本 - 不依赖特定编译器
"""

import os
import sys
import subprocess
import platform
from datetime import datetime

def log(message):
    """输出带时间戳的日志"""
    timestamp = datetime.now().strftime('%Y-%m-%d %H:%M:%S')
    print(f"[{timestamp}] {message}")

def find_compiler():
    """查找可用的C++编译器"""
    compilers = {
        "g++": ["g++", "--version"],
        "clang++": ["clang++", "--version"],
        "cl": ["cl.exe", "--version"]
    }
    
    for name, cmd in compilers.items():
        try:
            result = subprocess.run(cmd, capture_output=True, text=True, timeout=5)
            if result.returncode == 0:
                return name, cmd[0]
        except:
            continue
    
    return None, None

def create_cpp23_test():
    """创建C++23功能测试代码"""
    cpp_code = '''#include <iostream>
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
        std::cout << "\\n1. std::format 测试:" << std::endl;
        auto now = std::chrono::system_clock::now();
        auto time_t = std::chrono::system_clock::to_time_t(now);
        auto* timeinfo = std::localtime(&time_t);
        
        std::string formatted_time = std::format("当前时间: {:%Y-%m-%d %H:%M:%S}", *timeinfo);
        std::cout << formatted_time << std::endl;
        std::cout << "✓ std::format 测试通过" << std::endl;
        
        // 2. std::span (C++20)
        std::cout << "\\n2. std::span 测试:" << std::endl;
        std::vector<int> numbers = {1, 2, 3, 4, 5};
        std::span<const int> span_test(numbers);
        
        std::cout << "std::span内容: ";
        for (const auto& num : span_test) {
            std::cout << num << " ";
        }
        std::cout << std::endl;
        std::cout << "✓ std::span 测试通过" << std::endl;
        
        // 3. 范围基础for循环和views (C++20)
        std::cout << "\\n3. 范围基础for循环测试:" << std::endl;
        std::cout << "iota范围: ";
        for (const auto& num : std::views::iota(1, 6)) {
            std::cout << num << " ";
        }
        std::cout << std::endl;
        std::cout << "✓ 范围for循环测试通过" << std::endl;
        
        // 4. 智能指针和现代内存管理
        std::cout << "\\n4. 智能指针测试:" << std::endl;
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
        std::cout << "\\n5. std::string_view 测试:" << std::endl;
        std::string original = "Hello, C++ World!";
        std::string_view view(original.c_str() + 7, 5);
        std::cout << "字符串视图: " << view << std::endl;
        std::cout << "✓ std::string_view 测试通过" << std::endl;
        
        // 6. 概念和约束 (C++20)
        std::cout << "\\n6. 现代C++特性测试:" << std::endl;
        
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
        std::cout << "\\n7. Lambda和捕获测试:" << std::endl;
        int multiplier = 10;
        
        auto lambda_test = [multiplier](int x) { return x * multiplier; };
        std::cout << "Lambda结果 (5 * 10): " << lambda_test(5) << std::endl;
        std::cout << "✓ Lambda测试通过" << std::endl;
        
        // 8. 时间测量
        const auto end_time = std::chrono::high_resolution_clock::now();
        const auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
        
        std::cout << "\\n=== 测试完成 ===" << std::endl;
        std::cout << "总耗时: " << duration.count() << " 毫秒" << std::endl;
        std::cout << "平台: " << platform.system() << " " << platform.machine() << std::endl;
        std::cout << "C++版本支持: C++17/C++20/C++23" << std::endl;
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return 1;
    }
}
'''
    
    with open("cpp23_test.cpp", "w", encoding="utf-8") as f:
        f.write(cpp_code)
    
    return "cpp23_test.cpp"

def compile_and_run(source_file, compiler):
    """编译并运行测试"""
    output_name = "cpp23_test"
    
    # 编译命令
    if compiler == "g++":
        compile_cmd = [
            "g++", "-std=c++23", "-O2", "-Wall", 
            source_file, "-o", output_name
        ]
    elif compiler == "clang++":
        compile_cmd = [
            "clang++", "-std=c++23", "-O2", "-Wall",
            source_file, "-o", output_name
        ]
    elif compiler == "cl":
        compile_cmd = [
            "cl.exe", "/std:c++23", "/O2", "/EHsc", 
            source_file, f"/Fe:{output_name}.exe"
        ]
    else:
        return False
    
    log(f"使用编译器: {compiler}")
    log(f"编译命令: {' '.join(compile_cmd)}")
    
    try:
        # 编译
        result = subprocess.run(compile_cmd, capture_output=True, text=True, timeout=60)
        
        if result.returncode == 0:
            log("编译成功!")
            
            # 运行程序
            if platform.system() == "Windows":
                run_cmd = [f"{output_name}.exe"]
            else:
                run_cmd = [f"./{output_name}"]
            
            log("运行测试程序...")
            run_result = subprocess.run(run_cmd, capture_output=True, text=True, timeout=30)
            
            if run_result.returncode == 0:
                log("程序运行成功!")
                print(run_result.stdout)
                return True
            else:
                log(f"程序运行失败: {run_result.stderr}")
                return False
        else:
            log(f"编译失败: {result.stderr}")
            return False
    
    except subprocess.TimeoutExpired:
        log("编译或运行超时")
        return False
    except Exception as e:
        log(f"执行错误: {e}")
        return False

def main():
    """主函数"""
    log("开始C++23现代特性测试")
    
    # 查找编译器
    compiler, compiler_path = find_compiler()
    
    if not compiler:
        log("未找到可用的C++编译器")
        log("请安装 g++, clang++ 或 Visual Studio")
        return
    
    log(f"找到编译器: {compiler}")
    if compiler_path:
        log(f"编译器路径: {compiler_path}")
    
    # 创建测试代码
    source_file = create_cpp23_test()
    log(f"创建测试文件: {source_file}")
    
    # 编译和运行
    if compile_and_run(source_file, compiler):
        log("测试完成 - 所有功能正常!")
    else:
        log("测试失败 - 请检查编译器设置")
    
    # 清理
    if os.path.exists(source_file):
        log(f"清理测试文件: {source_file}")
        # 不删除源文件，保留给用户查看

if __name__ == "__main__":
    main()