#pragma once
#include <string>
#include "core/List.h"
#include "ui/widgets/Button.h"

class Modal
{
private:
    bool open;
    std::string title;
    std::string message;
    int requestId;
    int answer;
    int answerFor;
    Button yesButton;
    Button noButton;
    List<std::string> lines;
    Rectangle box;

    void layout();

public:
    Modal();

    void show(const std::string& heading, const std::string& text, int id, const std::string& yesLabel, const std::string& noLabel);
    bool isOpen() const;
    int takeAnswer(int id);

    void update();
    void draw() const;
};