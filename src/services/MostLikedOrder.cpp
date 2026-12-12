#include "services/MostLikedOrder.h"

bool MostLikedOrder::operator()(const Post& first, const Post& second) const
{
    if (first.likeCount() != second.likeCount())
    {
        return first.likeCount() > second.likeCount();
    }
    return first > second;
}

std::string MostLikedOrder::name() const
{
    return "Most liked";
}