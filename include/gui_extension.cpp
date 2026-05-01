#include "gui_extension.hpp"
#include <algorithm>
#include <vector>

namespace GUIExtension
{

    namespace NamespaceCoordinateCalculation
    {
        int CoordinateCalculation(int total_length, int molecule, int denominator)
        {
            return total_length * molecule / denominator;
        }
        int CoordCalc(int total_length, int molecule, int denominator)
        {
            return total_length * molecule / denominator;
        }

        int CoordinateCalculation(int total_length, double decimal_percentage){
            return (int)(total_length * decimal_percentage);
        }
        int CoordCalc(int total_length, double decimal_percentage){
            return (int)(total_length * decimal_percentage);
        }

        float CoordinateCalculationF(int total_length, double decimal_percentage){
            return (float)(total_length * decimal_percentage);
        }
        float CoordCalcF(int total_length, double decimal_percentage){
            return (float)(total_length * decimal_percentage);
        }

    }

    namespace DrawTextHorizontal
    {
        void DrawTextPro(Font font, const char *text, Vector2 position, float fontSize, float spacing, Color tint, horizontal current_horizontal)
        {
            Vector2 text_size = MeasureTextEx(font, text, fontSize, spacing);
            switch ( current_horizontal )
            {
                case Left:
                    position.y -= text_size.y / 2;
                    position.y = std::max(position.y, 0.0f);
                    DrawTextEx(font, text, position, fontSize, spacing, tint);
                    break;
                case Center:
                    position.x -= text_size.x / 2;
                    position.x = std::max(position.x, 0.0f);
                    position.y -= text_size.y / 2;
                    position.y = std::max(position.y, 0.0f);
                    DrawTextEx(font, text, position, fontSize, spacing, tint);
                    break;
                case Right:
                    position.x -= text_size.x;
                    position.x = std::max(position.x, 0.0f);
                    position.y -= text_size.y / 2;
                    position.y = std::max(position.y, 0.0f);
                    DrawTextEx(font, text, position, fontSize, spacing, tint);
                    break;
            }
        }

        void DrawTextPro(Font font, std::string st, Vector2 position, float fontSize, float spacing, Color tint, horizontal current_horizontal)
        {
            DrawTextPro(font, st.c_str(), position, fontSize, spacing, tint, current_horizontal);
        }

        void DrawTextPara(Font font, std::string text, Vector2 position, float fontSize, Vector2 spacing, float para_width, Color tint){
            if(para_width <= 0 || text.size()-1 == 0) return;
            std::string text_draw;
            for(int i = 0; i <= text.size() - 1; i++){
                if(text[i] == '\n'){
                    DrawTextEx(font, text_draw.c_str(), position, fontSize, spacing.x, tint);
                    position.y += spacing.y;
                    text_draw.clear();
                    continue;
                }
                if(MeasureTextEx(font, text_draw.c_str(), fontSize, spacing.x).x + MeasureTextEx(font, &text[i], fontSize, spacing.x).x > para_width){
                    if (!text_draw.empty()) {
                        // 先绘制当前行，再换行
                        DrawTextEx(font, text_draw.c_str(), position, fontSize, spacing.x, tint);
                        position.y += spacing.y;
                        text_draw.clear();
                        // 不加 i--，但把当前字符加入新行，避免丢失
                        text_draw += text[i];
                    } else {
                        // 当前行空但字符超宽：强制放入并换行
                        text_draw += text[i];
                        DrawTextEx(font, text_draw.c_str(), position, fontSize, spacing.x, tint);
                        position.y += spacing.y;
                        text_draw.clear();
                    }
                    continue;
                }
                text_draw += text[i];
            }
    
            if (!text_draw.empty()){ // 最后一行
                DrawTextEx(font, text_draw.c_str(), position, fontSize, spacing.x, tint);
            }
        }

    }
    
    namespace NamespaceButton
    {
        // 初始化
        Button CreateButton(Vector2 position, Vector2 size, Color tint, Font font, const char *text, float text_size, float text_spacing, Color text_tint)
        {
            return (Button){
                .position = position,
                .size = size,
                .tint = tint,
                .font = font,
                .text = text,
                .text_size = text_size,
                .text_spacing = text_spacing,
                .text_tint = text_tint,
                .is_pressed = false
            };
        }

        // 绘制
        void DrawButton(Button button){
            button.position.x -= button.size.x / 2;
            button.position.y -= button.size.y /2;
            DrawRectangleV(button.position, button.size, button.tint);
            button.position.x += button.size.x / 2;
            button.position.y += button.size.y /2;
            // 处理字符串
            Vector2 text_size = MeasureTextEx(button.font, button.text,button.text_size, button.text_spacing);
            button.position.x -= text_size.x /2;
            button.position.y -= button.text_size /2;
            DrawTextEx(button.font, button.text, button.position, button.text_size, button.text_spacing, button.text_tint);
        }

        // 检查是否点击
        bool IsButtonClicked(Button *button){
            Vector2 mousePos = GetMousePosition(); // 获取鼠标位置
            // 检查鼠标是否在按钮范围内
            bool isMouseOver = CheckCollisionPointRec(mousePos, 
            (Rectangle){
                button->position.x - button->size.x/2, 
                button->position.y - button->size.y/2, 
                button->size.x, 
                button->size.y
            });
            bool isMousePressed = IsMouseButtonPressed(MOUSE_LEFT_BUTTON); // 检查鼠标左键是否按下
            button->is_pressed = isMouseOver && isMousePressed; // 更新按钮状态
            return button->is_pressed; // 返回button的is_pressed项的值
        }

    }

    namespace FontCh
    {
        Font LoadFontCh(const char *fileName, int fontSize)
        {
            // 定义要加载的 Unicode 范围（例如基本汉字 0x4E00-0x9FFF）
            std::vector<int> fontChars;
            for (int i = 32; i < 127; i++) fontChars.push_back(i); // 添加ASCII字符
            for (int i = 0x4E00; i <= 0x9FFF; i++) fontChars.push_back(i); // 添加汉字
            for (int i = 0x3400; i <= 0x4DBF; i++) fontChars.push_back(i); // 扩展A区 (3400-4DBF) - 6592个字符
            for (int i = 0xFF00; i <= 0xFFEF; i++) fontChars.push_back(i); // 全角标点符号
            for (int i = 0x0021; i <= 0x002F; i++) fontChars.push_back(i); // 常用标点：!"#$%&'()*+,-./
            for (int i = 0x003A; i <= 0x0040; i++) fontChars.push_back(i); // 常用标点：:;<=>?@
            for (int i = 0x005B; i <= 0x0060; i++) fontChars.push_back(i); // 常用标点：[\]^_`
            for (int i = 0x007B; i <= 0x007E; i++) fontChars.push_back(i); // 常用标点：{|}~
            for (int i = 0x2000; i <= 0x206F; i++) fontChars.push_back(i); // 常用标点：通用标点符号（空格、引号、连字符、省略号等）
            for (int i = 0x3000; i <= 0x303F; i++) fontChars.push_back(i); // 中文标点
            for (int i = 0x2070; i <= 0x209F; i++) fontChars.push_back(i); // 上标与下标
            for (int i = 0x00B9; i <= 0x00B9; i++) fontChars.push_back(i); // ¹
            for (int i = 0x00B2; i <= 0x00B3; i++) fontChars.push_back(i); // ²³
            fontChars.push_back(0); // 必须包含 0（NULL 终止符）

            // 加载字体
            return LoadFontEx(fileName, fontSize, fontChars.data(), fontChars.size());
        }
    }
}