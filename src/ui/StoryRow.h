#pragma once
#include "raylib.h"
#include "core/List.h"
#include "ui/AppContext.h"

class StoryRow
{
private:
    AppContext& app;
    List<int> authors;
    int knownStamp;
    int knownUser;
    double nextCheck;
    float top;
    float width;
    float shift;

    StoryRow(const StoryRow& other) = delete;
    StoryRow& operator=(const StoryRow& other) = delete;

    Rectangle circleRect(int index, float y) const;
    Rectangle addRect(float y) const;
    Rectangle leftArrow(float y) const;
    Rectangle rightArrow(float y, float rowWidth) const;
    float contentWidth() const;
    float maxShift(float rowWidth) const;
    void clampShift();

public:
    static constexpr float height = 104.0f;

    explicit StoryRow(AppContext& context);

    void refresh();
    void refreshIfNeeded();
    void place(float y, float rowWidth);
    bool handleArrows();
    bool addPressed() const;
    int pressedIndex() const;

    int authorCount() const;
    int authorAt(int index) const;
    bool hasStories(int index) const;
    void collectWatchable(List<int>& result) const;

    void draw(float y, float rowWidth) const;
};
