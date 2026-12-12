#pragma once
#include <exception>
#include <string>

class AppException : public std::exception
{
protected:
    std::string message;

public:
    explicit AppException(const std::string& text)
        : message(text)
    {
    }

    const char* what() const noexcept override
    {
        return message.c_str();
    }
};

class ValidationException : public AppException
{
public:
    explicit ValidationException(const std::string& text)
        : AppException(text)
    {
    }
};

class FileException : public AppException
{
public:
    explicit FileException(const std::string& text)
        : AppException(text)
    {
    }
};

class PermissionException : public AppException
{
public:
    explicit PermissionException(const std::string& text)
        : AppException(text)
    {
    }
};