#include <question_data.hpp>
#include <string>
#include <random>
#include <iostream>
#include <fstream>

namespace QuestionData
{
    std::string to_string(Reason reason)
    {
        switch (reason)
        {
        case RA:
            return "A";
        case RB:
            return "B";
        case RC:
            return "C";
        case RD:
            return "D";
        default:
            return ""; 
        }
    }

    Reason stor(std::string st)
    {
        if(st == "A") return RA;
        else if(st == "B") return RB;
        else if(st == "C") return RC;
        else return RD;
    }
    
    void Questions::AddQuestion(std::string question, std::string option1, std::string option2, std::string option3, std::string option4, Reason reason)
    {
        questions.push_back({question, {option1, option2, option3, option4}, reason, false});
    }

    void Questions::AddQuestion(std::string file_path)
    {
        Question q;
        int line_num = 0;
        std::string line; // 每行的内容

        std::ifstream file(file_path);
        while (std::getline(file, line))
        {
            switch (line_num)
            {
            case 0:
                q.question = line;
                break;
            case 1:  // 第2行：选项1
            case 2:  // 第3行：选项2
            case 3:  // 第4行：选项3
            case 4:  // 第5行：选项4
                q.option[line_num - 1] = line;
                break;
            case 5:
                q.reason = stor(line);
                break;
            }
            q.done = false;

            line_num ++;
            if(line_num == 6){
                questions.emplace_back(q);
                q = Question{};
                line_num = 0;
            }
        }
        file.close();
    }

    void Questions::DelQuestion(int index)
    {
        // 检查索引是否有效
        if (index >= 0 && index < questions.size())
        {
            questions.erase(questions.begin() + index);
        }
    }

    int Questions::GetSize()
    {
        return questions.size();
    }

    std::string Questions::GetQuestion(int index)
    {
        // 检查索引是否有效
        if (index >= 0 && index < questions.size()) {
            return questions[index].question;
        }
        return "";
    }

    std::string Questions::GetOption(int index, int option_index)
    {
        // 检查索引是否有效
        if (index >= 0 && index < questions.size()) {
            if(option_index >= 0 && option_index <= 3)
            {
                return questions[index].option[option_index];
            }
        }
        return "";
    }

    Reason Questions::GetReason(int index)
    {
        // 检查索引是否有效
        if (index >= 0 && index < questions.size()) {
            return questions[index].reason;
        }
        return RA;
    }

    bool Questions::GetIsDone(int index)
    {
        // 检查索引是否有效
        if (index >= 0 && index < questions.size()) {
            return questions[index].done;
        }
        return false;
    }

    int Questions::GetDoneCount(bool is_done)
    {
        int count = 0;
        for(int i = 0; i < questions.size(); i++)
        {
            if(questions[i].done) count++;
        }
        if(is_done) return count;
        else return questions.size() - count;
    }

    int Questions::GetQuestionIndexUndone(std::mt19937& gen)
    {
        if (GetDoneCount(false) == 0) return -1;
        
        std::uniform_int_distribution<> dis(0, GetSize() - 1);
        int index;
        do {
            index = dis(gen);
        } while (GetIsDone(index));
        return index;
    }

    void Questions::SetDone(int index, bool is_done)
    {
        // 检查索引是否有效
        if (index >= 0 && index < questions.size()) {
            questions[index].done = is_done;
        }
    }

    void Questions::SetAllDone(bool is_done)
    {
        for(int i = 0; i < questions.size(); i++)
        {
            questions[i].done = is_done;
        }
    }
    
}