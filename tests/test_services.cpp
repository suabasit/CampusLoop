#include "doctest.h"
#include "core/Exceptions.h"
#include "models/PollPost.h"
#include "models/PostFactory.h"
#include "services/FileCipher.h"
#include "services/InsightsService.h"
#include "services/RelationManager.h"
#include <filesystem>
#include <memory>

namespace
{
    // Runs a test in an empty folder, so real app data is never touched.
    struct CleanFolder
    {
        std::filesystem::path previous;
        std::filesystem::path folder;

        CleanFolder()
            : previous(std::filesystem::current_path()), folder(previous / "test-data")
        {
            std::filesystem::remove_all(folder);
            std::filesystem::create_directories(folder);
            std::filesystem::current_path(folder);
        }

        ~CleanFolder()
        {
            std::filesystem::current_path(previous);
            std::error_code problem;
            std::filesystem::remove_all(folder, problem);
        }
    };

    Student* join(UserManager& users, const std::string& name, const std::string& id)
    {
        return users.signUpStudent(name, name, "password1", StudentId(id));
    }
}

TEST_CASE("Sign-up refuses duplicates and login checks the password")
{
    UserManager users;
    join(users, "alice", "cs26-0001");
    CHECK_THROWS_AS(join(users, "alice", "cs26-0002"), AppException);
    CHECK_THROWS_AS(join(users, "bob", "cs26-0001"), AppException);
    CHECK(users.login("alice", "password1")->getUsername() == "alice");
    CHECK_THROWS_AS(users.login("alice", "nope"), AppException);
}

TEST_CASE("Private accounts have to approve followers")
{
    UserManager users;
    int alice = join(users, "alice", "cs26-0001")->getId();
    Student* bob = join(users, "bob", "cs26-0002");
    bob->setPrivate(true);
    users.follow(alice, bob->getId());
    CHECK_FALSE(users.isFollowing(alice, bob->getId()));
    CHECK(users.hasPendingRequest(alice, bob->getId()));
    users.acceptRequest(alice, bob->getId());
    CHECK(users.isFollowing(alice, bob->getId()));
}

TEST_CASE("Each person has one vote in a poll")
{
    List<std::string> options;
    options.add("Yes");
    options.add("No");
    std::unique_ptr<Post> post(PostFactory::makePoll(1, "Lunch?", options));
    PollPost* poll = dynamic_cast<PollPost*>(post.get());
    REQUIRE(poll != nullptr);
    poll->vote(7, 0);
    try
    {
        poll->vote(7, 1);
    }
    catch (const AppException&)
    {
    }
    CHECK(poll->totalVotes() == 1);
}

TEST_CASE("Encrypted data round-trips and tampering is detected")
{
    CleanFolder folder;
    std::string secret = "meet at the library";
    std::string sealed = FileCipher::encrypt(secret);
    CHECK(FileCipher::isEncrypted(sealed));
    CHECK(sealed.find(secret) == std::string::npos);
    CHECK(FileCipher::decrypt(sealed, "test") == secret);
    sealed[sealed.length() - 1] ^= 1;
    CHECK_THROWS_AS(FileCipher::decrypt(sealed, "test"), FileException);
}

TEST_CASE("Accounts and posts survive a save and load")
{
    CleanFolder folder;
    int alice = 0;
    int postId = 0;
    {
        UserManager users;
        PostManager posts;
        alice = join(users, "alice", "cs26-0001")->getId();
        Post* post = PostFactory::makeText(alice, "Hello #campus");
        post->toggleLike(alice);
        posts.addPost(post);
        postId = post->getId();
        posts.addComment(postId, alice, "First");
        std::filesystem::create_directories("data");
        users.save();
        posts.save();
    }
    UserManager users;
    PostManager posts;
    users.load();
    posts.load();
    REQUIRE(users.findById(alice) != nullptr);
    CHECK(users.login("alice", "password1")->getId() == alice);
    REQUIRE(posts.findById(postId) != nullptr);
    CHECK(posts.findById(postId)->getCaption() == "Hello #campus");
    CHECK(posts.findById(postId)->isLikedBy(alice));
    CHECK(posts.commentCountOf(postId) == 1);
}

TEST_CASE("Insights add up likes and comments and rank posts")
{
    UserManager users;
    PostManager posts;
    RelationManager relations;
    VisibilityService rules(users, relations);
    InsightsService insights(posts, users, rules);
    Time now = Time::now();

    int alice = join(users, "alice", "cs26-0001")->getId();
    int bob = join(users, "bob", "cs26-0002")->getId();
    users.follow(bob, alice);
    CHECK(insights.reportFor(alice, now).posts == 0);

    Post* quiet = PostFactory::makeText(alice, "Nobody likes this #quiet");
    posts.addPost(quiet);
    Post* loud = PostFactory::makeText(alice, "Everybody likes this #loud");
    loud->toggleLike(bob);
    loud->moveBack(30LL * 24 * 3600);
    posts.addPost(loud);
    posts.addComment(loud->getId(), bob, "Nice");
    Post* draft = PostFactory::makeText(alice, "Unfinished #loud");
    draft->setDraft(true);
    draft->toggleLike(bob);
    posts.addPost(draft);

    InsightsReport report = insights.reportFor(alice, now);
    CHECK(report.posts == 2);
    CHECK(report.likes == 1);
    CHECK(report.comments == 1);
    CHECK(report.followers == 1);
    CHECK(report.averageEngagement() == doctest::Approx(1.0f));
    REQUIRE(report.top.count() == 2);
    CHECK(report.top[0].postId == loud->getId());
    CHECK(report.bestTag.find("loud") != std::string::npos);
    CHECK(report.postsPerDay[InsightsReport::dayCount - 1] == 1);
    CHECK(report.postsPerDay[0] == 0);
}
