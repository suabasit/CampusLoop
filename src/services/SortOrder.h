#pragma once
#include <string>
#include "core/List.h"
#include "models/Post.h"

class SortOrder
{
public:
    virtual ~SortOrder();

    virtual bool operator()(const Post& first, const Post& second) const = 0;
    virtual bool allows(const Post& post, int viewerId) const;
    virtual std::string name() const = 0;

    void apply(List<Post*>& list) const;
};