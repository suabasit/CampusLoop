#include "app/SeedData.h"
#include "models/Student.h"
#include "models/Faculty.h"
#include "models/Society.h"
#include "models/Admin.h"
#include "models/Bot.h"
#include "models/PollPost.h"
#include "models/EventPost.h"
#include "models/PostFactory.h"
#include "core/Exceptions.h"
#include "core/List.h"
#include <iostream>

namespace
{
    const long long minute = 60;
    const long long hour = 60 * minute;
    const long long day = 24 * hour;

    const char* artNames[] = { "sunset", "lake", "city", "forest", "beach", "aurora" };

    std::string artPath(const std::string& name)
    {
        return "resources/art/" + name + ".png";
    }

    // Fills the sample campus through the same services the screens use, so
    // likes, comments and follows also create their notifications.
    class CampusBuilder
    {
    private:
        PostManager& posts;
        ImageStore& images;
        StoryManager& stories;
        InteractionService& actions;

    public:
        CampusBuilder(PostManager& postManager, ImageStore& imageStore, StoryManager& storyManager, InteractionService& interactions)
            : posts(postManager), images(imageStore), stories(storyManager), actions(interactions)
        {
        }

        int post(Post* made, long long age)
        {
            made->moveBack(age);
            posts.addPost(made);
            return made->getId();
        }

        std::string picture(const std::string& name)
        {
            return images.importFile(artPath(name), "posts");
        }

        void like(int postId, const List<int>& people)
        {
            for (int i = 0; i < people.count(); i++)
            {
                actions.togglePostLike(people[i], postId);
            }
        }

        Comment* comment(int userId, int postId, const std::string& text, long long age)
        {
            Comment* made = actions.addComment(userId, postId, text);
            made->moveBack(age);
            return made;
        }

        void reply(int userId, Comment* parent, const std::string& text, long long age)
        {
            actions.addReply(userId, parent->getId(), text)->moveBack(age);
        }

        void message(int from, int to, const std::string& text, long long age)
        {
            Chat* chat = actions.openChat(from, to);
            actions.sendText(from, chat->getId(), text)->moveBack(age);
        }

        void story(int authorId, const std::string& art, const std::string& caption, long long age)
        {
            Story* made = new Story(authorId, images.importFile(artPath(art), "stories"), caption);
            made->moveBack(age);
            stories.add(made);
        }
    };

    List<int> people(std::initializer_list<int> ids)
    {
        List<int> result;
        for (int id : ids)
        {
            result.add(id);
        }
        return result;
    }
}

void SeedData::createIfEmpty(UserManager& users, PostManager& posts, ImageStore& images, StoryManager& stories, InteractionService& actions)
{
    if (users.count() > 0)
    {
        return;
    }

    users.addAccount(new Admin("admin", "Campus Admin", "admin123"));
    Faculty* doctor = new Faculty("dr_ahmed", "Dr Ahmed", "faculty1", "Computer Science");
    users.addAccount(doctor);
    Society* robotics = new Society("robotics_soc", "Robotics Society", "robotics1", "Building robots, one blown fuse at a time.");
    users.addAccount(robotics);
    Bot* buddy = new Bot("buddy", "Practice Buddy");
    users.addAccount(buddy);

    Student* ayesha = users.signUpStudent("ayesha_r", "Ayesha Rehman", "password1", StudentId("cs26-1001"));
    Student* hamza = users.signUpStudent("hamza_k", "Hamza Khan", "password1", StudentId("cs26-1002"));
    Student* sara = users.signUpStudent("sara_m", "Sara Malik", "password1", StudentId("ee26-1003"));
    Student* bilal = users.signUpStudent("bilal_a", "Bilal Ahmed", "password1", StudentId("cs26-1004"));
    ayesha->setBio("Computer science. Coffee first, then code.");
    hamza->setBio("Algorithms, cricket and bad puns");
    sara->setBio("Electrical engineering + @robotics_soc");
    bilal->setBio("Looking for my wallet. Again.");
    doctor->setBio("Teaching algorithms and software design");

    Student* students[4] = { ayesha, hamza, sara, bilal };
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if (i != j)
            {
                users.follow(students[i]->getId(), students[j]->getId());
            }
        }
        users.follow(students[i]->getId(), doctor->getId());
        users.follow(students[i]->getId(), robotics->getId());
        users.follow(students[i]->getId(), buddy->getId());
    }

    int a = ayesha->getId();
    int h = hamza->getId();
    int s = sara->getId();
    int b = bilal->getId();
    int d = doctor->getId();
    int r = robotics->getId();

    CampusBuilder campus(posts, images, stories, actions);
    try
    {
        int first = campus.post(PostFactory::makeText(a, "First day back on campus :tada: #campus #newsemester"), 5 * day + 3 * hour);
        campus.like(first, people({ h, s }));

        int sunset = campus.post(PostFactory::makePhoto(a, "Sunset from the library roof #campus #sunset", campus.picture("sunset")), 2 * day + 4 * hour);
        campus.like(sunset, people({ h, s, b, r }));
        Comment* praise = campus.comment(h, sunset, "How did you get up there?", 2 * day);
        campus.reply(a, praise, "Ask the librarian very nicely", 2 * day - hour);
        campus.comment(s, sunset, "This should be the campus homepage", day + 20 * hour);

        List<std::string> trip;
        trip.add(campus.picture("lake"));
        trip.add(campus.picture("forest"));
        trip.add(campus.picture("beach"));
        int carousel = campus.post(PostFactory::makeCarousel(s, "Three days, three stops with @robotics_soc #fieldtrip", trip), day + 6 * hour);
        campus.like(carousel, people({ a, h, r }));
        campus.comment(a, carousel, "The second one looks like a wallpaper", day + 2 * hour);

        int study = campus.post(PostFactory::makeText(h, "Anyone up for a study group before the *algorithms* quiz? #algorithms #study"), day + 2 * hour);
        campus.like(study, people({ a, b }));
        campus.comment(a, study, "Count me in. Library, 5 pm?", day);

        campus.post(PostFactory::makeLostFound(b, false, "Black wallet", "Library, second floor", "Leather, with my ID card inside."), 20 * hour);

        Time workshop = Time::now() + 3 * day;
        int event = campus.post(PostFactory::makeEvent(r, "Line-follower workshop", "Build a robot in one afternoon. Parts are provided. #robotics", "Engineering lab 2", workshop), 9 * hour);
        campus.like(event, people({ a, s, b }));
        actions.respondEvent(s, event, RsvpGoing);
        actions.respondEvent(b, event, RsvpGoing);
        actions.respondEvent(h, event, RsvpMaybe);

        List<std::string> days;
        days.add("Friday");
        days.add("Saturday");
        days.add("Sunday");
        int poll = campus.post(PostFactory::makePoll(d, "Which day suits the extra revision class?", days), 6 * hour);
        actions.votePoll(h, poll, 0);
        actions.votePoll(s, poll, 1);
        actions.votePoll(b, poll, 1);

        int coffee = campus.post(PostFactory::makeText(a, "Found a bug that only happens when I am *not* looking at it :joy: #study"), 3 * hour);
        campus.like(coffee, people({ h, s, b }));
        campus.comment(b, coffee, "Have you tried looking at it harder?", 2 * hour);

        campus.post(PostFactory::makeNotice(*doctor, "Quiz on Monday", "The quiz covers graphs, shortest paths and greedy algorithms. Bring your ID card. #algorithms"), 90 * minute);

        campus.story(s, "aurora", "Night drive", 4 * hour);
        campus.story(h, "city", "Late bus home", 2 * hour);

        campus.message(a, h, "Are we still on for the study group?", 50 * minute);
        campus.message(h, a, "Yes! Library, 5 pm", 45 * minute);
        campus.message(h, a, "Bring your notes on Dijkstra please :pray:", 44 * minute);
        campus.message(s, a, "You have to come to the robotics workshop", 30 * minute);
        campus.message(buddy->getId(), a, "Hi, I am Practice Buddy. Write me something and I will answer!", 10 * minute);
    }
    catch (const AppException& problem)
    {
        // The app works without sample content, so carry on with what there is.
        std::cerr << "Sample data: " << problem.what() << std::endl;
    }
}

void SeedData::createArtIfEmpty(ImageStore& images)
{
    List<std::string> existing;
    images.listIn("art", existing);
    if (existing.count() > 0)
    {
        return;
    }
    try
    {
        for (const char* name : artNames)
        {
            images.importFile(artPath(name), "art");
        }
    }
    catch (const AppException& problem)
    {
        std::cerr << "Sample pictures: " << problem.what() << std::endl;
    }
}
