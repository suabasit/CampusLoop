#include "app/Application.h"

int main()
{
    // Static, because the browser build returns to the page while the app keeps running.
    static Application app;
    app.run();
    return 0;
}
