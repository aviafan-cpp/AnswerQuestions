#ifndef GUI_EXTENSION
#define GUI_EXTENSION

#include "raylib.h"
#include <string>
#include <string.h>

namespace GUIExtension
{
    enum horizontal {Left, Center, Right};

    namespace NamespaceCoordinateCalculation
    {

        int CoordinateCalculation(int total_length, int molecule, int denominator); // 坐标计算
        int CoordCalc(int total_length, int molecule, int denominator); // 别名
        int CoordinateCalculation(int total_length, double decimal_percentage); // 坐标计算（小数百分比）
        int CoordCalc(int total_length, double decimal_percentage);
        float CoordinateCalculationF(int total_length, double decimal_percentage); // 坐标计算（小数百分比）（浮点数）
        float CoordCalcF(int total_length, double decimal_percentage);
        
    }

    namespace DrawTextHorizontal
    {
        
        void DrawTextPro(Font font, const char *text, Vector2 position, float fontSize, float spacing, Color tint, horizontal current_horizontal);
        void DrawTextPro(Font font, std::string st, Vector2 position, float fontSize, float spacing, Color tint, horizontal current_horizontal);
        void DrawTextPara(Font font, std::string text, Vector2 position, float fontSize, Vector2 spacing, float para_width, Color tint);

    }

    namespace NamespaceButton
    {

        struct Button{
            Vector2 position;
            Vector2 size;
            Color tint;
            Font font;
            const char *text;
            float text_size;
            float text_spacing;
            Color text_tint;
            bool is_pressed; // 按下
        }; // 按钮

        // 初始化
        Button CreateButton(Vector2 position, Vector2 size, Color tint, Font font, const char *text, float text_size, float text_spacing, Color text_tint);
        // 绘制
        void DrawButton(Button button);
        // 检查是否点击
        bool IsButtonClicked(Button *button);

    }

    namespace FontCh
    {
        Font LoadFontCh(const char *fileName, int fontSize);
    }

}

#endif