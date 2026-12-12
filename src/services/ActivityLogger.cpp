#include "services/ActivityLogger.h"
#include "services/FileManager.h"
#include "core/Time.h"
#include "core/Exceptions.h"
#include <iostream>
#include <sstream>

void ActivityLogger::onEvent(const Event& event)
{
    std::ostringstream line;
    line << Time::now() << " " << event.kindName();
    line << " actor=" << event.getActorId();
    line << " user=" << event.getTargetUserId();
    line << " target=" << event.getTargetId();
    if (!event.getText().empty())
    {
        line << " " << event.getText();
    }

    try
    {
        FileManager::appendLine("activity.log", line.str());
    }
    catch (const FileException& problem)
    {
        std::cerr << "Activity log: " << problem.what() << std::endl;
    }
}