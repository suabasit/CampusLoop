#pragma once
#include <string>

class Toast
{
private:
    std::string text;
    double until;
    bool showing;

public:
    Toast();

    void show(const std::string& message, double seconds);
    bool isVisible() const;

    void update();
    void draw() const;
};