#pragma once
#include "core/List.h"
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"

class HighlightEditScreen : public Screen
{
private:
    int highlightId;
    TextBox nameBox;
    Button saveButton;
    Button deleteButton;
    ScrollView scroll;
    List<int> storyIds;
    List<int> chosen;

    HighlightEditScreen(const HighlightEditScreen& other) = delete;
    HighlightEditScreen& operator=(const HighlightEditScreen& other) = delete;

    float tileWidth() const;
    float tileHeight() const;
    Rectangle tileRect(int index, float top) const;
    void toggle(int storyId);
    void saveNow();
    void deleteNow();

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    HighlightEditScreen(AppContext& context, int highlight);

    void onShow() override;
};
