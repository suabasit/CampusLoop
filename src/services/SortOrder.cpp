#include "services/SortOrder.h"

SortOrder::~SortOrder()
{
}

bool SortOrder::allows(const Post& post, int viewerId) const
{
    return true;
}

void SortOrder::apply(List<Post*>& list) const
{
    for (int i = 1; i < list.count(); i++)
    {
        Post* current = list[i];
        int j = i - 1;
        while (j >= 0 && (*this)(*current, *list[j]))
        {
            list[j + 1] = list[j];
            j--;
        }
        list[j + 1] = current;
    }
}