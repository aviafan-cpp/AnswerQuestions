#include <fstream>
#include <string>
#include <filesystem>
#include <exception>
#include <random>

#include "raylib.h"
#include "gui_extension.hpp"
#include "win_message_box.hpp"
#include "question_data.hpp"

using namespace GUIExtension;
using namespace GUIExtension::NamespaceCoordinateCalculation;
using namespace GUIExtension::DrawTextHorizontal;
using namespace GUIExtension::NamespaceButton;

const int designWidth = 800; // 设计分辨率宽度
const int designHeight = 500; // 设计分辨率高度
const int designRefreshRate = 30; // 设计帧率
std::string currentDir; // 当前目录
const char* currentDirChar; // char类型的当前目录

Font main_font;
bool running = true; // 软件继续运行
enum DrawPage {StartMenu, AnswerQuestions};
DrawPage draw_page = StartMenu;
QuestionData::Questions g_questions;  // 全局题库对象

int now_question = 0; // 当前题目
int remaining_question = 0; // 剩余题目数量
int all_question = 0;
int win_question = 0;

bool HasNotASCII(const std::string& str);
std::string GetDir(std::string path);

int main(int argc, const char* argv[])
{
    std::random_device rd;
    std::mt19937 gen(rd());

    currentDir = GetDir(argv[0]);
    if(currentDir == "") currentDir = std::filesystem::current_path().string(); // 如果无法获取，获取工作目录
    currentDirChar = currentDir.c_str(); // 同步到char

    if(HasNotASCII(currentDir)) WinMessageBox::MessageBoxAuto("路径含有中文字符！", "error");
    
    if(argc == 1) g_questions.AddQuestion(currentDir + "\\question_data.txt");
    else g_questions.AddQuestion(argv[1]);
    
    InitWindow(designWidth, designHeight, "答题");

    SetTargetFPS(designRefreshRate); // 设置帧率
    main_font = FontCh::LoadFontCh((currentDir + "\\Font\\LXGWWenKai-Regular.ttf").c_str(), 40);
    if (main_font.texture.id == 0)
    {
        WinMessageBox::MessageBoxAuto("字体加载失败！", "error");
        main_font = GetFontDefault();
    }

    while(!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(RAYWHITE);

        switch (draw_page)
        {
        case StartMenu:
        {
            // StartMenu
            DrawTextPro(main_font, "答题", Vector2{CoordCalcF(designWidth, 0.5), 10}, 40, 5, SKYBLUE, Center);
            if(argc == 1)
                DrawTextPro(main_font, currentDir + "\\question_data.txt", Vector2{CoordCalcF(designWidth, 0.5), 100}, 20, 0, SKYBLUE, Center);
            else
                DrawTextPro(main_font, argv[1], Vector2{CoordCalcF(designWidth, 0.5), 100}, 20, 0, SKYBLUE, Center);
            DrawTextPro(main_font, "您可以通过给本程序添加启动参数的方式选择文件。", Vector2{CoordCalcF(designWidth, 0.5), 120}, 20, 5, SKYBLUE, Center);
            DrawTextPro(main_font, "否则则会加载软件位置下的question_data.txt文件。", Vector2{CoordCalcF(designWidth, 0.5), 140}, 20, 5, SKYBLUE, Center);
            DrawTextPro(main_font,
                        ("共" + std::to_string(g_questions.GetSize()) + "题，已做" + std::to_string(g_questions.GetDoneCount(true)) + "题。"),
                        Vector2{CoordCalcF(designWidth, 0.5), 160}, 20, 5, SKYBLUE, Center);
            DrawTextPro(main_font, "版本0.3.0。", Vector2{CoordCalcF(designWidth, 0.5), 420}, 20, 5, SKYBLUE, Center);   
            DrawTextPro(main_font, "Bilibili:一个飞友_cpp(https://github.com/aviafan-cpp)开发，", Vector2{CoordCalcF(designWidth, 0.5), 440}, 20, 5, SKYBLUE, Center);
            DrawTextPro(main_font, "字体LXGW(https://github.com/lxgw/LxgwWenKai)，", Vector2{CoordCalcF(designWidth, 0.5), 460}, 20, 5, SKYBLUE, Center);
            DrawTextPro(main_font, "图形库Raylib(https://www.raylib.com/)。", Vector2{CoordCalcF(designWidth, 0.5), 480}, 20, 5, SKYBLUE, Center);

            Button AutoQuestion = CreateButton(
                Vector2{CoordCalcF(designWidth, 0.15), 220}, Vector2{80, 30}, SKYBLUE,
                main_font, (std::to_string(g_questions.GetSize()) + "道题").c_str(), 20, 5, BLUE
            );
            Button btn5 = CreateButton(
                Vector2{CoordCalcF(designWidth, 0.35), 220}, Vector2{60, 30}, SKYBLUE,
                main_font, "5道题", 20, 5, BLUE
            );
            Button btn10 = CreateButton(
                Vector2{CoordCalcF(designWidth, 0.6), 220}, Vector2{80, 30}, SKYBLUE,
                main_font, "10道题", 20, 5, BLUE
            );
            Button btn20 = CreateButton(
                Vector2{CoordCalcF(designWidth, 0.85), 220}, Vector2{80, 30}, SKYBLUE,
                main_font, "20道题", 20, 5, BLUE
            );
            DrawButton(AutoQuestion);
            DrawButton(btn5);
            DrawButton(btn10);
            DrawButton(btn20);
            if(IsButtonClicked(&AutoQuestion))
            {
                all_question = g_questions.GetSize();
                remaining_question = all_question;
                win_question = 0;
                now_question = 0;
                draw_page = AnswerQuestions;
                g_questions.SetAllDone(false);
                break;
            }
            for(int i = 5; i <= 20; i += 5)
            {
                if(i == 15) continue;
                bool is_clicked = false;
                switch (i)
                {
                case 5:{is_clicked = IsButtonClicked(&btn5);break;}
                case 10:{is_clicked = IsButtonClicked(&btn10);break;}
                case 20:{is_clicked = IsButtonClicked(&btn20);break;}
                default:break;
                }
                if(is_clicked  && g_questions.GetSize() >= i)
                {
                    all_question = i;
                    remaining_question = i;
                    win_question = 0;
                    now_question = g_questions.GetQuestionIndexUndone(gen);
                    draw_page = AnswerQuestions;
                    break;
                }
            }

            Button ExitButton = CreateButton(
                Vector2{CoordCalcF(designWidth, 0.5), 260}, Vector2{60, 30}, BLUE,
                main_font, "退出", 20, 5, SKYBLUE
            );
            DrawButton(ExitButton);
            if(IsButtonClicked(&ExitButton)){
                running = false;
            }
            break;
        }
        
        case AnswerQuestions:
        {
            // 完成判断
            if(remaining_question == 0)
            {
                if(all_question <= 0)
                {
                    WinMessageBox::MessageBoxAuto("总题数不应为0！", "error");
                }

                if (win_question == all_question)
                {
                    WinMessageBox::MessageBoxAuto("恭喜！！你做对了所有题！！", "info");
                }
                else if (win_question == 0)
                {
                    WinMessageBox::MessageBoxAuto("你是来故意找茬是不是？", "info");
                }
                else
                {
                    WinMessageBox::MessageBoxAuto("你做对了" + std::to_string(win_question) + "题，占比"
                    + std::to_string(float(win_question) / float(all_question)) + "。", "info");
                }

                draw_page = StartMenu;
                continue;
            }

            if(now_question < 0 || now_question > g_questions.GetSize()) now_question = 0;

            for(int i = 0; i < 4; i++)
            {
                Button Button = CreateButton(
                    Vector2{CoordCalcF(designWidth, 0.5), float(100 * (i+1))}, Vector2{700, 60}, SKYBLUE,
                    main_font, (g_questions.GetOption(now_question, i)).c_str(),  40, 0, BLUE
                );
                DrawButton(Button);
                if(IsButtonClicked(&Button) && remaining_question)
                {
                    QuestionData::Reason this_reason;
                    switch (i)
                    {
                    case 0:
                        this_reason = QuestionData::RA;
                        break;
                    case 1:
                        this_reason = QuestionData::RB;
                        break;
                    case 2:
                        this_reason = QuestionData::RC;
                        break;
                    case 3:
                        this_reason = QuestionData::RD;
                        break;
                    }
                    
                    if(this_reason == g_questions.GetReason(now_question))
                    {
                        win_question++;
                        WinMessageBox::MessageBoxAuto("正确！", "info");
                    }
                    else
                    {
                        WinMessageBox::MessageBoxAuto("错误！答案是" + QuestionData::to_string(g_questions.GetReason(now_question)) + "。", "info");
                    }
                    
                    g_questions.SetDone(now_question, true);
                    remaining_question--;

                    // 随机题目
                    if(g_questions.GetDoneCount(false) == 0)
                    {
                        WinMessageBox::MessageBoxAuto("没有可以做的题目了！\n将为您重置题库。", "warning");
                        g_questions.SetAllDone(false);
                    }

                    now_question = g_questions.GetQuestionIndexUndone(gen);
                }
            }

            DrawTextPro(main_font, g_questions.GetQuestion(now_question), Vector2{CoordCalcF(designWidth, 0.5), 25}, 40, 0, BLACK, Center);
            DrawTextPro(main_font, ("(" + std::to_string(all_question - remaining_question) + "/" + std::to_string(all_question) + ")，已答对" + std::to_string(win_question) + "题。").c_str(),
                        Vector2{CoordCalcF(designWidth, 0.5), 480}, 20, 5, BLACK, Center);
            Button ExitButton = CreateButton(
                Vector2{CoordCalcF(designWidth, 0.1), 480}, Vector2{60, 30}, BLUE,
                main_font, "退出", 20, 5, SKYBLUE
            );
            Button FullQuestionButton = CreateButton
            (
                Vector2{CoordCalcF(designWidth, 0.8), 480}, Vector2{200, 30}, BLUE,
                main_font, "使用系统弹窗查看题目", 20, 0, SKYBLUE
            );
            DrawButton(ExitButton);
            DrawButton(FullQuestionButton);
            if(IsButtonClicked(&ExitButton))
            {
                draw_page = StartMenu;
                break;
            }
            if(IsButtonClicked(&FullQuestionButton))
            {
                std::string draw_data = g_questions.GetQuestion(now_question);
                for(int i = 0; i < 4; i++)
                {
                    draw_data += "\n" + g_questions.GetOption(now_question, i);
                }
                WinMessageBox::MessageBoxAuto(draw_data, "info");
            }
        }
        }

        EndDrawing();

        if(!running) break;
    }

    UnloadFont(main_font); // 卸载字体

    return 0;
}

bool HasNotASCII(const std::string& str)
{
    for (unsigned char c : str) {
        if (c > 0x7F) {  // 非ASCII字符
            return true;
        }
    }
    return false;
}

std::string GetDir(std::string path)
{
    std::filesystem::path p(path);
    // 去掉最后一个文件名，返回父目录
    std::filesystem::path parent = p.parent_path();
    
    // 如果 parent_path() 返回空，可能是当前目录的情况，返回空字符串
    if (parent.empty()) {
        return "";
    }
    
    // 返回字符串形式（自动使用系统分隔符）
    return parent.string();
}