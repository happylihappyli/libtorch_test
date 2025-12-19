#!/usr/bin/env python3
import subprocess
import os
import sys

# 获取当前工作目录
cwd = os.getcwd()

# 运行模拟测试程序
exe_path = os.path.join(cwd, "bin", "test_mock_libtorch.exe")
print(f"运行: {exe_path}")

try:
    # 指定UTF-8编码
    result = subprocess.run([exe_path], capture_output=True, text=True, encoding='utf-8')
    print("=== 模拟测试输出 ===")
    print(result.stdout)
    if result.stderr:
        print("=== 错误信息 ===")
        print(result.stderr)
    print(f"=== 执行结果: {result.returncode} ===")
except UnicodeDecodeError as e:
    print(f"编码错误: {str(e)}")
    # 尝试使用latin-1编码
    try:
        result = subprocess.run([exe_path], capture_output=True, text=True, encoding='latin-1')
        print("=== 模拟测试输出 (latin-1编码) ===")
        print(result.stdout)
        if result.stderr:
            print("=== 错误信息 ===")
            print(result.stderr)
        print(f"=== 执行结果: {result.returncode} ===")
    except Exception as e:
        print(f"运行测试时出错: {str(e)}")
except Exception as e:
    print(f"运行测试时出错: {str(e)}")