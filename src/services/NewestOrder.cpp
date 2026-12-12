#include "services/NewestOrder.h"

bool NewestOrder::operator()(const Post& first, const Post& second) const
{
    return first > second;
}

std::string NewestOrder::name() const
{
    return "Newest";
}