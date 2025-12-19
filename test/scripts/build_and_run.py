#!/usr/bin/env python3
"""
运行构建和测试脚本
该脚本将从test目录调用根目录中的SConstruct文件进行构建和测试
"""
import subprocess
import os
import sys
import time
from datetime import datetime

def run_command(cmd, description):
    """运行命令并输出结果"""
    print(f"\n=== {description} ===")
    print(f"运行命令: {cmd}")
    start_time = time.time()
    
    try:
        result = subprocess.run(
            cmd,
            shell=True,
            capture_output=True,
            text=True,
            encoding='utf-8',
            timeout=300  # 5分钟超时
        )
        
        end_time = time.time()
        duration = end_time - start_time
        
        print(f"执行时间: {duration:.2f} 秒")
        print(f"返回代码: {result.returncode}")
        
        if result.stdout:
            print("标准输出:")
            print(result.stdout)
            
        if result.stderr:
            print("错误输出:")
            print(result.stderr)
            
        return result.returncode == 0
    
    except subprocess.TimeoutExpired:
        print(f"命令执行超时: {cmd}")
        return False
    except Exception as e:
        print(f"执行命令时出错: {str(e)}")
        return False

def main():
    # 获取脚本目录和项目根目录
    script_dir = os.path.dirname(os.path.abspath(__file__))
    project_root = os.path.abspath(os.path.join(script_dir, "..", ".."))
    
    # 更改到项目根目录
    os.chdir(project_root)
    print(f"当前工作目录: {os.getcwd()}")
    
    # 显示开始时间
    print(f"\n开始时间: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}")
    
    # 构建模拟LibTorch测试
    if not run_command("scons -f SConstruct_mock -j 1", "构建模拟LibTorch测试"):
        print("构建模拟LibTorch测试失败")
        return 1
    
    # 运行模拟LibTorch测试
    if not run_command("python test/run_mock_test.py", "运行模拟LibTorch测试"):
        print("运行模拟LibTorch测试失败")
        return 1
    
    # 构建简单测试
    if not run_command("scons -f SConstruct_simple", "构建简单测试"):
        print("构建简单测试失败")
        return 1
    
    # 运行简单测试
    if not run_command("python test/run_simple_test.py", "运行简单测试"):
        print("运行简单测试失败")
        return 1
    
    # 构建主要LibTorch测试（如果可用）
    if not run_command("scons -j 1", "构建LibTorch测试"):
        print("构建LibTorch测试失败")
        return 1
    
    # 运行主要测试（如果可执行文件存在）
    test_exe = os.path.join(project_root, "bin", "test_libtorch.exe")
    if os.path.exists(test_exe):
        if not run_command(f"python test/run_main_test.py", "运行LibTorch测试"):
            print("运行LibTorch测试失败")
            return 1
    
    # 显示结束时间
    print(f"\n结束时间: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}")
    print("\n所有测试已完成")
    return 0

if __name__ == "__main__":
    sys.exit(main())