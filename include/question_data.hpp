#ifndef QUESTION_DATA
#define QUESTION_DATA

#include <string>
#include <vector>
#include <random>

namespace QuestionData
{
    enum Reason {RA, RB, RC, RD};
    std::string to_string(Reason reason);
    Reason stor(std::string st);

    struct Question
    {
        std::string question;
        std::string option[4];
        Reason reason;
        bool done = false;
    };

    struct Questions
    {
        private:
        std::vector<Question> questions;

        public:
        void AddQuestion(std::string question, std::string option1, std::string option2, std::string option3, std::string option4, Reason reason);
        void AddQuestion(std::string file_path);
        void DelQuestion(int index);
        int GetSize();

        std::string GetQuestion(int index);
        std::string GetOption(int index, int option_index);
        Reason GetReason(int index);
        bool GetIsDone(int index);
        int GetDoneCount(bool is_done);
        int GetQuestionIndexUndone(std::mt19937& gen);

        void SetDone(int index, bool is_done);
        void SetAllDone(bool is_done);
    };
    
}

#endif