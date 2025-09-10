#ifndef DRAGGABLELABEL_H
#define DRAGGABLELABEL_H

#include <QLabel>
#include <QMouseEvent>
#include <QDrag>
#include <QMimeData>


class DraggableLabel : public QLabel {
    Q_OBJECT
public:
    explicit DraggableLabel(const QString &text, QWidget *parent = nullptr);
    QPoint m_dragStartPosition;
    QString fullPath;

protected:
    void mouseDoubleClickEvent(QMouseEvent* event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void dragEnterEvent(QDragEnterEvent *event) override;

    void dropEvent(QDropEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
};

#endif // DRAGGABLELABEL_H
