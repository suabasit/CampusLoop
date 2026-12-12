#include "ui/screens/NewPostScreen.h"
#include "ui/screens/ScreenManager.h"
#include "ui/forms/PhotoForm.h"
#include "ui/forms/CarouselForm.h"
#include "ui/forms/TextForm.h"
#include "ui/forms/PollForm.h"
#include "ui/forms/LostFoundForm.h"
#include "ui/forms/NoticeForm.h"
#include "ui/forms/EventForm.h"
#include "ui/Painter.h"
#include "core/Theme.h"
#include "core/Exceptions.h"
#include "core/Time.h"

namespace
{
    const char* kindNames[7] = { "Photo", "Carousel", "Text", "Poll", "Event", "Lost & found", "Notice" };
}

NewPostScreen::NewPostScreen(AppContext& context)
    : Screen(context, "New post"), shareButton("Share", ButtonFilled), draftButton("Draft", ButtonOutline),
    scheduleButton("Schedule", ButtonOutline), capsuleButton("Capsule", ButtonOutline), form(nullptr), kindIndex(0)
{
    dateBox.setPlaceholder("2026-12-05");
    dateBox.setMaxLength(10);
    timeBox.setPlaceholder("18:30");
    timeBox.setMaxLength(5);
    scheduleButton.setTooltip("Publish automatically at this date and time");
    capsuleButton.setTooltip("Hide until this date, then open with an animation");
    for (int i = 0; i < kindCount; i++)
    {
        kindButtons[i].setLabel(kindNames[i]);
    }
}

NewPostScreen::~NewPostScreen()
{
    delete form;
}

bool NewPostScreen::usesTopBar() const
{
    return false;
}

bool NewPostScreen::kindAllowed(int index) const
{
    if (index != 6)
    {
        return true;
    }
    Account* me = app.currentUser();
    if (me == nullptr)
    {
        return false;
    }
    return me->canPostNotice();
}

PostForm* NewPostScreen::makeForm(int index)
{
    if (index == 1)
    {
        return new CarouselForm(app, navigator());
    }
    if (index == 2)
    {
        return new TextForm(app, navigator());
    }
    if (index == 3)
    {
        return new PollForm(app, navigator());
    }
    if (index == 4)
    {
        return new EventForm(app, navigator());
    }
    if (index == 5)
    {
        return new LostFoundForm(app, navigator());
    }
    if (index == 6)
    {
        return new NoticeForm(app, navigator());
    }
    return new PhotoForm(app, navigator());
}

void NewPostScreen::onShow()
{
    if (form == nullptr)
    {
        form = makeForm(kindIndex);
    }
}

void NewPostScreen::onResize()
{
    float chipWidth = (area.width - 24.0f - 16.0f) / 3.0f;
    for (int i = 0; i < kindCount; i++)
    {
        float x = 12.0f + (i % 3) * (chipWidth + 8.0f);
        float y = area.y + 44.0f + 8.0f + (i / 3) * 42.0f;
        kindButtons[i].setBounds(Rectangle{ x, y, chipWidth, 36.0f });
    }
    shareButton.setBounds(Rectangle{ area.width - 92.0f, area.y + 4.0f, 80.0f, 36.0f });
    draftButton.setBounds(Rectangle{ area.width - 92.0f - 86.0f, area.y + 4.0f, 80.0f, 36.0f });
    float stripY = area.y + 186.0f;
    dateBox.setBounds(Rectangle{ 58.0f, stripY, 108.0f, 36.0f });
    timeBox.setBounds(Rectangle{ 172.0f, stripY, 64.0f, 36.0f });
    float rest = area.width - 12.0f - 242.0f;
    float each = (rest - 6.0f) / 2.0f;
    scheduleButton.setBounds(Rectangle{ 242.0f, stripY, each, 36.0f });
    capsuleButton.setBounds(Rectangle{ 242.0f + each + 6.0f, stripY, each, 36.0f });
    scroll.setBounds(Rectangle{ 0.0f, area.y + headerHeight, area.width, area.height - headerHeight });
}

void NewPostScreen::chooseKind(int index)
{
    delete form;
    form = nullptr;
    kindIndex = index;
    form = makeForm(index);
    scroll.scrollToTop();
}

void NewPostScreen::publishNow()
{
    try
    {
        Post* post = form->build();
        app.actions.publish(post);
        form->reset();
        navigator().say("Posted");
        app.requestTab(0);
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
    }
}

void NewPostScreen::draftNow()
{
    try
    {
        Post* post = form->build();
        app.actions.saveDraft(post);
        form->reset();
        navigator().say("Saved to drafts. Find it in Settings, Drafts and scheduled");
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
    }
}

void NewPostScreen::laterNow(bool asCapsule)
{
    Time when;
    if (!Time::parse(dateBox.getText(), timeBox.getText(), when))
    {
        navigator().say("Date must look like 2026-12-05 and time like 18:30");
        return;
    }
    if (when <= Time::now())
    {
        navigator().say("Pick a time in the future");
        return;
    }
    try
    {
        Post* post = form->build();
        app.actions.publishLater(post, when, asCapsule);
        form->reset();
        dateBox.clear();
        timeBox.clear();
        std::string moment = when.toDateString() + " at " + when.toClockString();
        if (asCapsule)
        {
            navigator().say("Time capsule sealed until " + moment);
        }
        else
        {
            navigator().say("Scheduled for " + moment);
        }
    }
    catch (const AppException& problem)
    {
        navigator().say(problem.what());
    }
}

void NewPostScreen::handleDrops()
{
    if (!IsFileDropped())
    {
        return;
    }
    FilePathList files = LoadDroppedFiles();
    if (form->wantsPicture())
    {
        int limit = static_cast<int>(files.count);
        if (limit > 5)
        {
            limit = 5;
        }
        for (int i = 0; i < limit; i++)
        {
            form->onFileChosen(files.paths[i]);
        }
    }
    else
    {
        navigator().say("This kind of post has no picture");
    }
    UnloadDroppedFiles(files);
}

void NewPostScreen::updateContent()
{
    if (form == nullptr)
    {
        form = makeForm(kindIndex);
    }

    int picked = -1;
    for (int i = 0; i < kindCount; i++)
    {
        kindButtons[i].setVisible(kindAllowed(i));
        if (i == kindIndex)
        {
            kindButtons[i].setStyle(ButtonFilled);
        }
        else
        {
            kindButtons[i].setStyle(ButtonOutline);
        }
        kindButtons[i].update();
        if (kindButtons[i].wasClicked() && i != kindIndex)
        {
            picked = i;
        }
    }
    shareButton.update();
    draftButton.update();
    dateBox.update();
    timeBox.update();
    scheduleButton.update();
    capsuleButton.update();
    if (picked != -1)
    {
        chooseKind(picked);
        return;
    }
    if (shareButton.wasClicked())
    {
        publishNow();
        return;
    }
    if (draftButton.wasClicked())
    {
        draftNow();
        return;
    }
    if (scheduleButton.wasClicked())
    {
        laterNow(false);
        return;
    }
    if (capsuleButton.wasClicked())
    {
        laterNow(true);
        return;
    }

    Rectangle view = scroll.getBounds();
    form->place(view.y - scroll.scrollY() + 8.0f, area.width);
    scroll.setContentHeight(form->getHeight() + 40.0f);
    scroll.update();
    handleDrops();

    scroll.beginInput();
    form->update();
    scroll.endInput();
}

void NewPostScreen::drawContent() const
{
    Theme& theme = Theme::get();
    DrawRectangle(0, static_cast<int>(area.y), static_cast<int>(area.width), static_cast<int>(headerHeight), theme.surface);
    DrawRectangle(0, static_cast<int>(area.y + headerHeight) - 1, static_cast<int>(area.width), 1, theme.border);
    Painter::text("New post", 16.0f, area.y + 12.0f, 20.0f, theme.text);
    shareButton.draw();
    draftButton.draw();
    Painter::text("Later:", 12.0f, area.y + 196.0f, 15.0f, theme.subtext);
    dateBox.draw();
    timeBox.draw();
    scheduleButton.draw();
    capsuleButton.draw();
    for (int i = 0; i < kindCount; i++)
    {
        kindButtons[i].draw();
    }

    if (form == nullptr)
    {
        return;
    }
    scroll.beginClip();
    form->draw();
    scroll.endClip();
    scroll.draw();
}