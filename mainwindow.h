#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "buttontopenfile.h"
#include "draggablelabel.h"
#include "mainarea.h"
#include "bookchapteritem.h"
#include <QStringListModel>
#include <QMainWindow>
#include <QtWidgets>
#include <qfilesystemmodel.h>
#include <qlistview.h>
#include <qpushbutton.h>
#include <qstandarditemmodel.h>
#include <qtreeview.h>
#include <QPdfDocument>
#include <QPdfView>
#include <QComboBox>
#include <QPdfBookmarkModel>
#include <QGuiApplication>
#include <QKeyEvent>
#include <QPainter>
#include <QVBoxLayout>
#include <QDebug>
#include <QFileDialog>
#include <qheaderview.h>
#include <qlistwidget.h>
#include <QAbstractAnimation>
#include <QColor>
#include <QLabel>
#include <QWidgetAction>
#include "./ui_mainwindow.h"
#include "draggablelabel.h"
#include <QPushButton>
#include <QApplication>
#include <QVBoxLayout>
#include <qfilesystemmodel.h>
#include <QPersistentModelIndex>
#include <QStyleFactory>
#include <QPainter>
#include <QPdfPageNavigator>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE
class MainWindow : public QMainWindow
{
    Q_OBJECT
protected:
    void paintEvent(QPaintEvent * event ) override;
    void resizeEvent(QResizeEvent *event) override;
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void findMaxLabelCount();
    void openNewTreeDir();
    void setBookmarks(QModelIndex parent, QModelIndex child, QStandardItem* par ,QStandardItem *ch );
    void setBookTreeView(QTreeView *newBookTreeView);
    void openFileDialog();
    MainArea *mArea;
    ButtonToOpenFile *button;
    QTreeView *fileTreeView;
    QTreeView *chapters;
    QPdfBookmarkModel *bookChapterModel;
    QFileSystemModel *fileModel;
    QStandardItemModel *modelforChapters;
    QPdfDocument *pdfDoc;
    QMenuBar *menuColumn1;
    QMenuBar *menuForOpenedBooks;
    QWidget *menuContainerForOpenedBooks;
    QHBoxLayout *menuLayout;
    DraggableLabel *selected = nullptr;
    int recursiveCalls = 0;
    short labelCount = 0;
    char labelMax = 0;
    QList<DraggableLabel*> listOfOpenBooks;
    BookChapterItem chaptersAndNumbers;


public slots:
    void onTreeViewChaptersDoubleClicked(const QModelIndex &index);
    void onTreeViewFilesDoubleClicked(const QModelIndex &index);
private:
    void setStyles();
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
