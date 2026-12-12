#pragma once
#include "core/List.h"
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "ui/widgets/TextBox.h"
#include "ui/widgets/Button.h"

class CollectionPickerScreen : public Screen
{
private:
    int postId;
    TextBox nameBox;
    Button createButton;
    ScrollView scroll;
    List<int> ids;
    int knownSaved;

    CollectionPickerScreen(const CollectionPickerScreen& other) = delete;
    CollectionPickerScreen& operator=(const CollectionPickerScreen& other) = delete;

    void rebuild();
    void createNow();
    void toggleRow(int index);
    bool rowHasPost(int index) const;

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    CollectionPickerScreen(AppContext& context, int id);

    void onShow() override;
};
