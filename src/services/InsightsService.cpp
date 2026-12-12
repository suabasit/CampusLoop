#include "services/InsightsService.h"
#include "core/TextParser.h"

float TypeInsight::average() const
{
    if (posts == 0)
    {
        return 0.0f;
    }
    return static_cast<float>(engagement) / posts;
}

int PostInsight::engagement() const
{
    return likes + comments;
}

int InsightsReport::engagement() const
{
    return likes + comments;
}

float InsightsReport::averageEngagement() const
{
    if (posts == 0)
    {
        return 0.0f;
    }
    return static_cast<float>(engagement()) / posts;
}

InsightsService::InsightsService(const PostManager& postManager, const UserManager& userManager, const VisibilityService& visibility)
    : posts(postManager), users(userManager), rules(visibility)
{
}

void InsightsService::addType(InsightsReport& report, const Post& post, int engagement)
{
    for (int i = 0; i < report.types.count(); i++)
    {
        if (report.types[i].name == post.getTypeName())
        {
            report.types[i].posts++;
            report.types[i].engagement += engagement;
            return;
        }
    }
    TypeInsight entry;
    entry.name = post.getTypeName();
    entry.posts = 1;
    entry.engagement = engagement;
    report.types.add(entry);
}

void InsightsService::addTop(InsightsReport& report, const PostInsight& entry)
{
    int position = 0;
    while (position < report.top.count() && report.top[position].engagement() >= entry.engagement())
    {
        position++;
    }
    if (position >= InsightsReport::topLimit)
    {
        return;
    }
    report.top.insertAt(position, entry);
    if (report.top.count() > InsightsReport::topLimit)
    {
        report.top.removeAt(InsightsReport::topLimit);
    }
}

void InsightsService::sortTypes(List<TypeInsight>& types)
{
    for (int i = 1; i < types.count(); i++)
    {
        TypeInsight moving = types[i];
        int j = i - 1;
        while (j >= 0 && types[j].average() < moving.average())
        {
            types[j + 1] = types[j];
            j--;
        }
        types[j + 1] = moving;
    }
}

InsightsReport InsightsService::reportFor(int userId, const Time& now) const
{
    InsightsReport report;
    report.followers = users.followerCount(userId);

    List<std::string> tags;
    List<int> tagScores;
    List<Post*> mine;
    posts.collectByAuthor(userId, mine);
    for (int i = 0; i < mine.count(); i++)
    {
        const Post& post = *mine[i];
        if (!post.isLiveAt(now) || rules.isGroupPost(post) || posts.isArchived(post.getId()))
        {
            continue;
        }

        PostInsight entry;
        entry.postId = post.getId();
        entry.preview = TextParser::withoutMarks(post.getPreview());
        entry.likes = post.likeCount();
        entry.comments = posts.commentCountOf(post.getId());

        report.posts++;
        report.likes += entry.likes;
        report.comments += entry.comments;
        addType(report, post, entry.engagement());
        addTop(report, entry);

        long long age = now.dayNumber() - post.getShownAt().dayNumber();
        if (age >= 0 && age < InsightsReport::dayCount)
        {
            report.postsPerDay[InsightsReport::dayCount - 1 - age]++;
        }

        List<std::string> postTags;
        post.getTags(postTags);
        for (int t = 0; t < postTags.count(); t++)
        {
            int index = tags.indexOf(postTags[t]);
            if (index == -1)
            {
                tags.add(postTags[t]);
                tagScores.add(0);
                index = tags.count() - 1;
            }
            tagScores[index] += entry.engagement();
        }
    }
    sortTypes(report.types);

    int best = 0;
    for (int i = 0; i < tags.count(); i++)
    {
        if (tagScores[i] > best)
        {
            best = tagScores[i];
            report.bestTag = tags[i];
        }
    }
    return report;
}
