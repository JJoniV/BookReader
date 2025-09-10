#include "buttontopenfile.h"
#include "mainwindow.h"


ButtonToOpenFile::ButtonToOpenFile(QString text,QWidget *parent)
    : QPushButton(text,parent)
{

}



bool ButtonToOpenFile::hitButton(const QPoint &pos) const
{
    QWidget* parentWidget = this->parentWidget();
    MainWindow* parent = dynamic_cast<MainWindow*>(parentWidget);
    parent->openFileDialog();
    return true;
}
