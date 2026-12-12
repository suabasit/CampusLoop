#pragma once
#include "ui/screens/Screen.h"

class ReportPostScreen : public Screen
{
private:
    int postId;
    int closeCount;

    ReportPostScreen(const ReportPostScreen& other) = delete;
    ReportPostScreen& operator=(const ReportPostScreen& other) = delete;

    Rectangle rowRect(int index) const;

protected:
    void updateContent() override;
    void drawContent() const override;

public:
    ReportPostScreen(AppContext& context, int id, int screensToClose);
};