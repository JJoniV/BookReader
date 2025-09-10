#ifndef MAINAREA_H
#define MAINAREA_H

#include <QWidget>
#include <QPainter>
#include <QPdfView>

class MainArea : public QWidget
{
    Q_OBJECT
public:
    QPdfView *pdfView;
    QPixmap *background;
    explicit MainArea(QWidget *parent = nullptr);
protected:
    void paintEvent(QPaintEvent * event) override;

signals:
};

#endif // MAINAREA_H
