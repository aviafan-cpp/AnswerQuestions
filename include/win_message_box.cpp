#include "win_message_box.hpp"
#include <windows.h>
#include <string>
#include <vector>

namespace WinMessageBox
{
    void MessageBoxAuto(std::string st, std::string type)
    {
        // 将 std::string 转换为 std::wstring
        int st_len = MultiByteToWideChar(CP_UTF8, 0, st.c_str(), -1, NULL, 0);
        std::vector<wchar_t> wst(st_len);
        MultiByteToWideChar(CP_UTF8, 0, st.c_str(), -1, wst.data(), st_len);
        
        int type_len = MultiByteToWideChar(CP_UTF8, 0, type.c_str(), -1, NULL, 0);
        std::vector<wchar_t> wtype(type_len);
        MultiByteToWideChar(CP_UTF8, 0, type.c_str(), -1, wtype.data(), type_len);
        
        // 根据 type 参数决定消息框类型
        UINT uType = MB_OK;
        
        std::wstring wtype_str = wtype.data();
        if (wtype_str == L"error")
            uType = MB_OK | MB_ICONERROR;
        else if (wtype_str == L"warning")
            uType = MB_OK | MB_ICONWARNING;
        else if (wtype_str == L"info")
            uType = MB_OK | MB_ICONINFORMATION;
        else if (wtype_str == L"question")
            uType = MB_YESNO | MB_ICONQUESTION;
        
        MessageBoxW(NULL, wst.data(), wtype.data(), uType);
    }
}