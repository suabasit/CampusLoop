#pragma once
#include <string>
#include "core/List.h"
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "ui/widgets/TextBox.h"
#include "ui/PostGrid.h"

class ExploreScreen : public Screen
{
private:
    TextBox searchBox;
    ScrollView scroll;
    PostGrid grid;
    List<int> people;
    List<std::string> tagNames;
    List<Rectangle> chipRects;
    std::string lastQuery;
    int knownPostCount;
    int knownFlags;
    float layoutWidth;
    float tagLabelY;
    float peopleLabelY;
    float peopleTop;
    float postsLabelY;
    float gridTop;
    bool searching;
    bool dirty;

    List<std::string> recentTerms;
    List<Rectangle> recentRects;
    List<Rectangle> removeRects;
    Rectangle clearAllRect;
    float recentLabelY;
    bool showRecent;

    void remember(const std::string& term);
    List<int> suggestedIds;
    List<int> suggestedCounts;
    float suggestLabelY;
    float suggestTop;

    ExploreScreen(const ExploreScreen& other) = delete;
    ExploreScreen& operator=(const ExploreScreen& other) = delete;

    void rebuild();
    void relayout();
    void handleTaps();

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    explicit ExploreScreen(AppContext& context);

    void onShow() override;
    bool usesTopBar() const override;
};