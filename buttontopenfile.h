#ifndef BUTTONTOPENFILE_H
#define BUTTONTOPENFILE_H


#include <QWidget>
#include <QMainWindow>
#include <QPushButton>

class ButtonToOpenFile : public QPushButton
{
    Q_OBJECT
public:
    explicit ButtonToOpenFile(QString text,QWidget *parent = nullptr);
    bool hiden = false;
protected:
    bool hitButton(const QPoint &pos) const override;

};

#endif // BUTTONTOPENFILE_H
