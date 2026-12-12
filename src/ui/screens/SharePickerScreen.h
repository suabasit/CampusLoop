#pragma once
#include <string>
#include "core/List.h"
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "ui/widgets/TextBox.h"

class SharePickerScreen : public Screen
{
private:
    int postId;
    TextBox searchBox;
    ScrollView scroll;
    List<int> allIds;
    List<int> shownIds;
    std::string lastQuery;

    SharePickerScreen(const SharePickerScreen& other) = delete;
    SharePickerScreen& operator=(const SharePickerScreen& other) = delete;

    void addPerson(int userId);
    void load();
    void filter();
    void shareWith(int userId);

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    SharePickerScreen(AppContext& context, int id);

    void onShow() override;
};
