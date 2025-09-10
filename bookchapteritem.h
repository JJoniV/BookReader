#ifndef BOOKCHAPTERITEM_H
#define BOOKCHAPTERITEM_H

#include <QStandardItem>

class BookChapterItem
{
public:
    QList<QString> PageChapter;
    QList<int> PageNumber;
    void clear();
    BookChapterItem();
};

#endif // BOOKCHAPTERITEM_H
