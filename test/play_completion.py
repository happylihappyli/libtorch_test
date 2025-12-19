# -*- coding: utf-8 -*-
"""
播放完成提示语音
"""

import pyttsx3
import time

def play_completion_sound():
    """播放完成提示语音"""
    try:
        # 初始化语音引擎
        engine = pyttsx3.init()
        
        # 设置语音参数
        voices = engine.getProperty('voices')
        if voices:
            engine.setProperty('voice', voices[0].id)  # 使用默认语音
        
        engine.setProperty('rate', 150)  # 设置语速
        engine.setProperty('volume', 0.8)  # 设置音量
        
        # 播放完成提示
        completion_text = "C++23测试完成！所有功能正常工作！"
        
        print("🎉 正在播放完成提示...")
        engine.say(completion_text)
        engine.runAndWait()
        
        print("✅ 任务完成！")
        
    except Exception as e:
        print(f"语音播放失败: {e}")
        # 如果语音引擎不可用，使用简单的文本提示
        print("🎉 C++23测试项目完成！所有现代C++特性正常工作！")

if __name__ == "__main__":
    play_completion_sound()