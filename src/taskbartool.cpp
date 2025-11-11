#include "taskbartool.h"
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

#ifdef _WIN32
#include <windows.h>

BOOL CALLBACK enum_callback(HWND hwnd, LPARAM param) {
    wchar_t window_title[256];
    GetWindowTextW(hwnd, window_title, 256);
    
    // 模糊匹配标题
    if (wcsstr(window_title, (wchar_t*)param) != nullptr) {
        // 隐藏窗口
        ShowWindow(hwnd, SW_HIDE);
        Sleep(50);
        
        // 修改样式：添加TOOLWINDOW + 移除APPWINDOW（关键！）
        LONG style = GetWindowLong(hwnd, GWL_EXSTYLE);
        style |= WS_EX_TOOLWINDOW;
        style &= ~WS_EX_APPWINDOW;  // 必须移除，否则无效
        
        SetWindowLong(hwnd, GWL_EXSTYLE, style);
        
        // 刷新并显示
        SetWindowPos(hwnd, NULL, 0, 0, 0, 0, SWP_FRAMECHANGED | SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER);
        ShowWindow(hwnd, SW_SHOW);
        
        return FALSE; // 找到即停止
    }
    return TRUE;
}
#endif

namespace godot {

void TaskBarTool::_bind_methods() {
    ClassDB::bind_method(D_METHOD("hide_taskbar_icon_by_title", "partial_title"), 
                        &TaskBarTool::hide_taskbar_icon_by_title);
}

void TaskBarTool::hide_taskbar_icon_by_title(const String& partial_title) {
#ifdef _WIN32
    CharString utf8 = partial_title.utf8();
    int wide_len = MultiByteToWideChar(CP_UTF8, 0, utf8.get_data(), -1, NULL, 0);
    wchar_t* wide_title = new wchar_t[wide_len];
    MultiByteToWideChar(CP_UTF8, 0, utf8.get_data(), -1, wide_title, wide_len);
    
    EnumWindows(enum_callback, (LPARAM)wide_title);
    
    delete[] wide_title;
#else
    UtilityFunctions::print("Windows only");
#endif
}

} // namespace godot