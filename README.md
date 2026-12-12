# CampusLoop

**A campus social network written from scratch in C++20. It runs as a desktop app and, through WebAssembly, in the browser.**

[**Try the live demo**](https://suabasit.github.io/campusloop/) · no install, one-click demo accounts

![The feed, insights, explore and story screens](docs/screenshots.png)

Students, faculty and societies share posts, run polls and events, report lost items, form study groups and chat. Everything on screen, from text boxes to scroll views, is drawn by the app's own widget toolkit on top of [raylib](https://www.raylib.com). There is no UI framework and no web view.

## Try it

Open the demo and pick a role on the login screen:

| Role | What to look at |
| --- | --- |
| Student | Feed, stories, chat with a bot that replies, insights |
| Faculty | Campus-wide notices and polls |
| Society | Events, members and roles |
| Admin | Moderation queue for reported posts |

Your changes are saved in your own browser only. "Reset demo" starts again. On a phone you can browse and tap, but typing needs a physical keyboard.

## Features

- **Posts:** text, photo with filters and cropping, carousel, poll, event with RSVPs, notice, lost and found. Drafts, scheduled posts and time capsules.
- **Social:** follow requests, private accounts, block, mute and restrict, comment threads, stories and highlights, collections.
- **Chat:** delivery and read status, reactions, unsend, photos, shared posts, message requests. Two desktops can chat directly over TCP.
- **Insights:** engagement totals, posts per day, the best post types and hashtags.
- **Wellbeing:** calm mode, quiet hours, usage reminders.
- **Text:** bold, links, hashtags, mentions and colour emoji, with custom layout, wrapping and hit-testing.

## How it is built

```
app        start-up, main loop, sample data
ui         widgets, screens, post cards, chat bubbles, text layout
services   managers, storage, encryption, networking, search, insights
models     accounts, posts, messages, notifications, groups
core       dates, parsing, events, binary files, password hashing
```

A layer may only include the layers below it.

- **Models never draw themselves.** Each post and message type has a matching card or bubble class, created by a factory.
- **Parts talk through an event bus.** Likes, follows and messages are published as events, and notifications, logging and desktop alerts subscribe to them.
- **Undo uses command objects.** Deleting a post or unsending a message waits in an undo queue before it becomes final.
- **Data is encrypted at rest.** Passwords are hashed with Argon2id and data files are sealed with libsodium's secretbox. Files are written to a temporary name and then renamed, so a crash cannot leave half a file. The key is stored next to the data, so this protects against tampering and casual reading, not against someone who can copy the whole folder.
- **One codebase, three targets.** The few differences between Windows, Linux and the browser sit behind small classes such as `Platform`, `FileDialog` and `NetLink`.
- **`List<T>` is hand-written.** The project avoids STL containers on purpose, to manage memory and ownership directly.

## Build it

You need CMake 3.22 or newer and a C++20 compiler. Dependencies are downloaded by CMake.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release
```

The program is `build/Release/CampusLoop.exe` with Visual Studio, or `build/CampusLoop` elsewhere. On Linux, install the X11 and Wayland packages listed in [ci.yml](.github/workflows/ci.yml) first.

For the browser version, with [Emscripten](https://emscripten.org) active:

```sh
emcmake cmake -S . -B build-web -DCMAKE_BUILD_TYPE=Release
cmake --build build-web
python -m http.server --directory build-web/site
```

Every push to `main` builds and tests on Windows and Linux, then publishes the demo to GitHub Pages. Pushing a tag such as `v1.0.0` also creates a release with a Windows download.

## Author

Designed and built by **Ahmad Basit**. Released under the [MIT License](LICENSE). Third-party work is listed in [CREDITS.md](CREDITS.md).
