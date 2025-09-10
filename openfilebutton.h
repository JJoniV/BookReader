#ifndef OPENFILEBUTTON_H
#define OPENFILEBUTTON_H

#include <QWidget>

class OpenFileButton : public QWidget,public QPushButton
{
    Q_OBJECT
public:
    explicit OpenFileButton(QWidget *parent = nullptr);

signals:
};

#endif // OPENFILEBUTTON_H
