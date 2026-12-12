#pragma once
#include <string>
#include "core/List.h"
#include "models/Post.h"
#include "services/PostManager.h"
#include "services/UserManager.h"
#include "services/VisibilityService.h"

struct TypeInsight
{
    std::string name;
    int posts = 0;
    int engagement = 0;

    float average() const;
};

struct PostInsight
{
    int postId = 0;
    std::string preview;
    int likes = 0;
    int comments = 0;

    int engagement() const;
};

struct InsightsReport
{
    static constexpr int dayCount = 7;
    static constexpr int topLimit = 3;

    int posts = 0;
    int likes = 0;
    int comments = 0;
    int followers = 0;
    int postsPerDay[dayCount] = {};   // oldest first, today last
    List<TypeInsight> types;          // best average first
    List<PostInsight> top;            // most engagement first
    std::string bestTag;

    int engagement() const;
    float averageEngagement() const;
};

// Works out how an account's published posts are doing. Engagement is likes plus comments.
class InsightsService
{
private:
    const PostManager& posts;
    const UserManager& users;
    const VisibilityService& rules;

    static void addType(InsightsReport& report, const Post& post, int engagement);
    static void addTop(InsightsReport& report, const PostInsight& entry);
    static void sortTypes(List<TypeInsight>& types);

public:
    InsightsService(const PostManager& postManager, const UserManager& userManager, const VisibilityService& visibility);

    InsightsReport reportFor(int userId, const Time& now) const;
};
