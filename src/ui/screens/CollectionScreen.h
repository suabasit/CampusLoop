#pragma once
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "ui/widgets/Button.h"
#include "ui/PostGrid.h"

class CollectionScreen : public Screen
{
private:
    int collectionId;
    ScrollView scroll;
    Button deleteButton;
    PostGrid grid;
    int knownSaved;
    int knownPosts;

    CollectionScreen(const CollectionScreen& other) = delete;
    CollectionScreen& operator=(const CollectionScreen& other) = delete;

    float stripH() const;
    void rebuild();

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    CollectionScreen(AppContext& context, int id);

    void onShow() override;
};
