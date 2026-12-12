#include "ui/actions/PostActionCatalog.h"
#include "ui/actions/ViewAuthorAction.h"
#include "ui/actions/EditPostAction.h"
#include "ui/actions/CopyTextAction.h"
#include "ui/actions/ReportPostAction.h"
#include "ui/actions/SaveToCollectionAction.h"
#include "ui/actions/SharePostAction.h"
#include "ui/actions/ArchivePostAction.h"
#include "ui/actions/UnarchivePostAction.h"
#include "ui/actions/PinPostAction.h"
#include "ui/actions/UnpinPostAction.h"
#include "ui/actions/RemovePostAction.h"
#include "ui/actions/PublishNowAction.h"

void PostActionCatalog::collectAllowed(const AppContext& app, const Post& post, List<const PostAction*>& result)
{
    static PublishNowAction publishNow;
    static ViewAuthorAction viewAuthor;
    static EditPostAction editPost;
    static CopyTextAction copyText;
    static SaveToCollectionAction saveToCollection;
    static SharePostAction sharePost;
    static PinPostAction pinPost;
    static UnpinPostAction unpinPost;
    static ArchivePostAction archivePost;
    static UnarchivePostAction unarchivePost;
    static ReportPostAction reportPost;
    static RemovePostAction removePost;

    const int total = 12;
    const PostAction* all[total] =
    {
        &publishNow, &viewAuthor, &editPost, &copyText, &saveToCollection, &sharePost,
        &pinPost, &unpinPost, &archivePost, &unarchivePost, &reportPost, &removePost
    };
    for (int i = 0; i < total; i++)
    {
        if (all[i]->allowedFor(app, post))
        {
            result.add(all[i]);
        }
    }
}
