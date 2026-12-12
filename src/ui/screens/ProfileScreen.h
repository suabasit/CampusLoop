#pragma once
#include "core/List.h"
#include "ui/screens/Screen.h"
#include "ui/widgets/ScrollView.h"
#include "ui/widgets/Button.h"
#include "ui/cards/PostCard.h"
#include "models/Account.h"

class ProfileScreen : public Screen
{
private:
    int userId;
    bool asTab;
    ScrollView scroll;
    Button gearButton;
    Button primaryButton;
    Button secondaryButton;
    Button moreButton;
    List<PostCard*> tiles;
    int knownPostCount;
    int knownFlags;
    int postTotal;
    int streakDays;
    bool menuOpen;
    float layoutWidth;
    float bioHeight;
    float buttonsOff;
    float tabsOff;
    float gridOff;
    float tileSize;
    bool dirty;
    int activeTab;
    List<int> collectionIds;
    int knownSaved;
    List<int> highlightIds;
    int knownStories;
    float highlightsOff;
    float highlightsHeight;
    float highlightShift;

    ProfileScreen(const ProfileScreen& other) = delete;
    ProfileScreen& operator=(const ProfileScreen& other) = delete;

    Account* findUser() const;
    bool isOwn() const;
    bool unavailable() const;
    bool blockedByMe() const;
    bool showsContent() const;
    int pendingCount() const;
    float countWidth() const;
    Rectangle countRect(float top, int index) const;
    Rectangle menuRect() const;
    bool showingSaved() const;
    Rectangle tabRect(float top, int index) const;
    float savedRowHeight() const;
    bool showsHighlights() const;
    int highlightSlots() const;
    Rectangle highlightRect(float top, int slot) const;
    Rectangle highlightArrow(float top, bool right) const;
    float maxHighlightShift() const;
    bool handleHighlightTap(float top);
    void drawHighlights(float top) const;

    void clearTiles();
    void refresh();
    void relayout();
    void placeButtons(float top);
    void onPrimary();
    void onSecondary();
    void openCount(int index);
    void handleTaps(float top);
    void handleMenuClick();
    void doBlock();
    void drawHeader(const Account& user, float top) const;
    void drawMenu() const;
    void drawSaved(float top) const;

protected:
    void updateContent() override;
    void drawContent() const override;
    void onResize() override;

public:
    ProfileScreen(AppContext& context, int id, bool tab);
    ~ProfileScreen();

    void onShow() override;
    bool usesTopBar() const override;
};