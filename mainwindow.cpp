#include "mainwindow.h"
#include <QPdfPageNavigator>



MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::MainWindow)
{


    ui->setupUi(this);


    this->setWindowState(Qt::WindowMaximized);
    this->findMaxLabelCount();



    this->setMouseTracking(true);
    button = new ButtonToOpenFile("Select file",this);
    mArea = new MainArea(this);


    fileModel = new QFileSystemModel(this);


    fileTreeView = new QTreeView(this);
    fileTreeView->setModel(fileModel);
    fileTreeView->hideColumn(1);
    fileTreeView->hideColumn(2);
    fileTreeView->hideColumn(3);
    fileTreeView->setColumnHidden(0, true);
    fileTreeView->setSelectionMode(QAbstractItemView::SingleSelection);
    fileTreeView->setAnimated(true);
    fileTreeView->setSortingEnabled(true);
    fileTreeView->setFocusPolicy(Qt::StrongFocus);


    pdfDoc = new QPdfDocument(this);


    bookChapterModel = new QPdfBookmarkModel(this);
    bookChapterModel->setDocument(pdfDoc);


    mArea->pdfView->setDocument(pdfDoc);

    modelforChapters = new QStandardItemModel(this);

    chapters = new QTreeView(this);
    chapters->setModel(modelforChapters);
    chapters->header()->hide();
    chapters->setSelectionMode(QAbstractItemView::SingleSelection);
    chapters->setAnimated(true);
    chapters->setSortingEnabled(true);



    menuColumn1 = menuBar();
    menuColumn1->setFixedHeight(menuColumn1->height()+2);

    QMenu *fileMenu = menuColumn1->addMenu("Options");

    QAction *openAction = new QAction("Open New Directory Tree", this);
    fileMenu->addAction(openAction);



    menuForOpenedBooks = new QMenuBar(this);
    menuContainerForOpenedBooks = new QWidget(menuForOpenedBooks);
    menuContainerForOpenedBooks->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Preferred);




    menuLayout = new QHBoxLayout(menuContainerForOpenedBooks);
    menuLayout->setContentsMargins(1, 2, 1, 2);
    menuLayout->setSizeConstraint(QLayout::SetMinAndMaxSize);

    connect(openAction, &QAction::triggered, this, &MainWindow::openNewTreeDir);
    connect(fileTreeView, &QTreeView::doubleClicked, this, &MainWindow::onTreeViewFilesDoubleClicked);
    connect(chapters, &QTreeView::doubleClicked, this, &MainWindow::onTreeViewChaptersDoubleClicked);

    setStyles();



}


MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::resizeEvent(QResizeEvent *event)
{
    const int currentPage = mArea->pdfView->pageNavigator()->currentPage();
    const QPointF currentPosition = mArea->pdfView->pageNavigator()->currentLocation();
    const qreal zoomFactor = mArea->pdfView->zoomFactor();

    QMainWindow::resizeEvent(event);

    QTimer::singleShot(0, [this, currentPage, currentPosition, zoomFactor]() {
        mArea->pdfView->setZoomFactor(zoomFactor);
        mArea->pdfView->pageNavigator()->jump(currentPage, currentPosition);
    });
}

void MainWindow::paintEvent(QPaintEvent * event)
{
    QPainter painter(this);
    menuContainerForOpenedBooks->setGeometry(0,0,menuForOpenedBooks->width(),menuForOpenedBooks->height());
    mArea->setGeometry(this->width()*0.15,50,this->width()*0.7,this->height()-50);

    fileTreeView->setGeometry(0, 25, this->width() * 0.15, this->height());
    chapters->setGeometry(this->width()*0.85,25,this->width()*0.15,this->height());
    menuColumn1->setGeometry(0, 0, this->width(), menuColumn1->height());
    menuForOpenedBooks->setGeometry(this->width() * 0.15,25,this->width() * 0.7,25);
    if(button->hiden){
        button->hide();
        fileTreeView->setColumnHidden(0, false);
        fileTreeView->header()->hide();
    } else {
        button->setGeometry(
            width() * 0.043,
            height() * 0.5,
            width() * 0.07,
            height() * 0.03
            );
        button->raise();
        mArea->pdfView->hide();
    }


}




void MainWindow::findMaxLabelCount()
{
    QScreen *screen = QApplication::primaryScreen();
    QRect screenGeometry = screen->geometry();

    int temp = screenGeometry.width() * 0.7;
    labelMax = temp / 100;
    labelMax -= 1;
}


void MainWindow::openNewTreeDir()
{
    if(button->hiden){
        openFileDialog();
        repaint();
    }
}


void MainWindow::onTreeViewFilesDoubleClicked(const QModelIndex &index) {
    if (index.isValid()) {
        QString filePath = fileModel->fileInfo(index).absoluteFilePath();
        if (filePath.endsWith(".pdf", Qt::CaseInsensitive) && labelCount < labelMax) {
            for(auto book : listOfOpenBooks){
                if(book->fullPath == filePath){
                    return;
                }
            }
            mArea->pdfView->show();
            mArea->pdfView->setZoomMode(QPdfView::ZoomMode::FitToWidth);
            labelCount++;
            QString fileName = fileModel->fileInfo(index).fileName();
            DraggableLabel *qLabel = new DraggableLabel(fileName, menuContainerForOpenedBooks);
            listOfOpenBooks.append(qLabel);
            qLabel->fullPath = filePath;
            qLabel->setFixedWidth(100);
            menuLayout->addWidget(qLabel);
            menuLayout->setAlignment(Qt::AlignLeft);

            if(this->selected != nullptr){
                this->selected->setStyleSheet("");
            }
            this->selected = qLabel;
            qLabel->setStyleSheet(
                "   color: white; "
                "   padding: 1px 1px ; "
                "   border-radius: 8px; "
                "   margin: 0px 0px 2px 2px; "
                "   background-color: rgba(127, 255, 212, 0.75); "
                );
                modelforChapters->clear();
                pdfDoc->load(filePath);
                this->chaptersAndNumbers.clear();
                setBookmarks(bookChapterModel->index(0,0),bookChapterModel->index(0,0),nullptr,nullptr);
                chapters->setModel(modelforChapters);
        }
    }
    update();
}

void MainWindow::onTreeViewChaptersDoubleClicked(const QModelIndex &index)
{
    int i = 0;
    while(i < this->chaptersAndNumbers.PageChapter.size()){
        QString tempChapter = this->chaptersAndNumbers.PageChapter[i];

        if(index.data().toString() == tempChapter){
            break;
        }
        ++i;
    }

    QPointF temp = this->mArea->pdfView->pageNavigator()->currentLocation();
    this->mArea->pdfView->pageNavigator()->jump(this->chaptersAndNumbers.PageNumber[i], temp,this->mArea->pdfView->pageNavigator()->currentZoom());
}




void MainWindow::openFileDialog()
{
    QString dirPath = QFileDialog::getExistingDirectory(
        this,
        tr("Select Directory"),
        QDir::homePath(),
        QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks
        );
    QModelIndex temp = fileModel->setRootPath(dirPath);
    this->fileTreeView->setRootIndex(temp);
    if (!dirPath.isEmpty()) {
        button->hiden = true;
        mArea->pdfView->setStyleSheet(R"(
    QScrollBar:vertical {
        border: none;
        background: #f0f0f0;
        width: 8px;
        margin: 0px;
    }
    QScrollBar::handle:vertical {
        background: #888;
        border-radius: 4px;
        min-height: 20px;
    }
    QScrollBar::handle:vertical:hover {
        background: #555;
    }
    QScrollBar::handle:vertical:pressed {
        background: #333;
    }
    QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
        background: none;
        height: 0px;
    }
        )");
        repaint();
    }
}

void MainWindow::setBookmarks(QModelIndex parent, QModelIndex child, QStandardItem* par = nullptr,QStandardItem *ch = nullptr){

    if(recursiveCalls == 0){
        for(int i = 0; i < bookChapterModel->rowCount(); ++i)
        {
            child = bookChapterModel->index(i,0);
            if(bookChapterModel->hasChildren(child)){
                ++recursiveCalls;
                ch = new QStandardItem();
                par = ch;
                ch->setEditable(false);
                ch->setData(QVariant(bookChapterModel->data(child,Qt::DisplayRole).toString()),Qt::DisplayRole);

                this->chaptersAndNumbers.PageChapter.append(QVariant(bookChapterModel->data(child,Qt::DisplayRole)).toString());
                this->chaptersAndNumbers.PageNumber.append(bookChapterModel->data(child,258).toInt());
                this->modelforChapters->appendRow(ch);
                setBookmarks(child,bookChapterModel->index(0,0,child),par,nullptr);
            } else if (bookChapterModel->rowCount() == i + 1){
                ch = new QStandardItem();
                ch->setEditable(false);
                ch->setData(QVariant(bookChapterModel->data(child,Qt::DisplayRole).toString()),Qt::DisplayRole);

                this->chaptersAndNumbers.PageChapter.append(QVariant(bookChapterModel->data(child,Qt::DisplayRole)).toString());
                this->chaptersAndNumbers.PageNumber.append(bookChapterModel->data(child,258).toInt());
                modelforChapters->appendRow(ch);
            } else {
                ch = new QStandardItem();
                par = ch;
                parent = child;
                ch->setEditable(false);
                ch->setData(QVariant(bookChapterModel->data(child,Qt::DisplayRole).toString()),Qt::DisplayRole);

                this->chaptersAndNumbers.PageChapter.append(QVariant(bookChapterModel->data(child,Qt::DisplayRole)).toString());
                this->chaptersAndNumbers.PageNumber.append(bookChapterModel->data(child,258).toInt());
                this->modelforChapters->appendRow(ch);
            }
        }
    } else if (recursiveCalls != 0) {
        for(int i = 0; i < bookChapterModel->rowCount(parent); ++i)
        {
            child = bookChapterModel->index(i,0,parent);
            if(bookChapterModel->hasChildren(child) && bookChapterModel->rowCount(parent) == i + 1){
                ++recursiveCalls;
                ch = new QStandardItem();
                ch->setEditable(false);
                ch->setData(QVariant(bookChapterModel->data(child,Qt::DisplayRole).toString()),Qt::DisplayRole);

                this->chaptersAndNumbers.PageChapter.append(QVariant(bookChapterModel->data(child,Qt::DisplayRole)).toString());
                this->chaptersAndNumbers.PageNumber.append(bookChapterModel->data(child,258).toInt());
                par->setChild(i,ch);

                setBookmarks(bookChapterModel->index(i,0,parent),bookChapterModel->index(0,0,child),ch,nullptr);
                --recursiveCalls;
            }
            else if (bookChapterModel->hasChildren(child)) {
                ++recursiveCalls;
                ch = new QStandardItem();
                ch->setEditable(false);
                ch->setData(QVariant(bookChapterModel->data(child,Qt::DisplayRole).toString()),Qt::DisplayRole);

                this->chaptersAndNumbers.PageChapter.append(QVariant(bookChapterModel->data(child,Qt::DisplayRole)).toString());
                this->chaptersAndNumbers.PageNumber.append(bookChapterModel->data(child,258).toInt());
                par->setChild(i,ch);

                setBookmarks(bookChapterModel->index(i,0,parent),bookChapterModel->index(0,0,child),ch,nullptr);
            } else if (bookChapterModel->rowCount(parent) == i + 1){
                --recursiveCalls;
                ch = new QStandardItem();
                ch->setEditable(false);
                ch->setData(QVariant(bookChapterModel->data(child,Qt::DisplayRole).toString()),Qt::DisplayRole);

                this->chaptersAndNumbers.PageChapter.append(QVariant(bookChapterModel->data(child,Qt::DisplayRole)).toString());
                this->chaptersAndNumbers.PageNumber.append(bookChapterModel->data(child,258).toInt());
                par->setChild(i,ch);

            } else {
                ch = new QStandardItem();
                ch->setEditable(false);
                ch->setData(QVariant(bookChapterModel->data(child,Qt::DisplayRole).toString()),Qt::DisplayRole);

                this->chaptersAndNumbers.PageChapter.append(QVariant(bookChapterModel->data(child,Qt::DisplayRole)).toString());
                this->chaptersAndNumbers.PageNumber.append(bookChapterModel->data(child,258).toInt());
                par->setChild(i,ch);

            }
        }
    }
}


void MainWindow::setStyles(){

    button->setStyleSheet(
        "QPushButton { "
        "  background-color: rgba(127, 255, 212, 0.5); "
        "   border-radius: 6px; "
        "   color: #fff; "
        "   font-family: system-ui; "
        "   text-align: center; "
        "} "
        );



    fileTreeView->setStyleSheet(
        R"(
    QScrollBar:vertical {
        border: none;
        background: #f0f0f0;
        width: 8px;
        margin: 0px;
    }
    QScrollBar::handle:vertical {
        background: #888;
        border-radius: 4px;
        min-height: 20px;
    }
    QScrollBar::handle:vertical:hover {
        background: #555;
    }
    QScrollBar::handle:vertical:pressed {
        background: #333;
    }
    QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
        background: none;
        height: 0px;
    }
        )"

        "QTreeView { "
        "   border: none; "
        "   background-color: black; "
        "   color: white; "
        "} "
        "QTreeView::item:selected { "
        "   background-color: rgba(127, 255, 212, 0.5); "
        "   color: white; "
        "} "
        "QTreeView::item:hover { "
        "   background-color: rgba(127, 255, 212, 0.3); "
        "} "
        );


    chapters->setStyleSheet(
        R"(
    QScrollBar:vertical {
        border: none;
        background: #f0f0f0;
        width: 8px;
        margin: 0px;
    }
    QScrollBar::handle:vertical {
        background: #888;
        border-radius: 4px;
        min-height: 20px;
    }
    QScrollBar::handle:vertical:hover {
        background: #555;
    }
    QScrollBar::handle:vertical:pressed {
        background: #333;
    }
    QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
        background: none;
        height: 0px;
    }
        )"
        "QTreeView { "
        "   border: none; "
        "   background-color: black; "
        "   color: white; "
        "} "
        "QTreeView::item:selected { "
        "   background-color: rgba(127, 255, 212, 0.5); "
        "   color: white; "
        "} "
        "QTreeView::item:hover { "
        "   background-color: rgba(127, 255, 212, 0.3); "
        "} "
        );


    menuColumn1->setObjectName("menuColumn1");
    menuColumn1->setStyleSheet(
        "#menuColumn1 { "
        "   background-color: black; "
        "   border-bottom: 1px solid gray; "
        "   height:19px;"

        "} "
        "#menuColumn1::item:selected { "
        "   background-color: rgba(127, 255, 212, 0.5); "
        "   padding-top: 0px; "
        "   padding-bottom: 2px; " // changes this if you want to fix the shifting down of the qmenu when you hover it. 2px to not move 0px to move
        "   margin: 0px; "
        "} "
        "QMenu::item:selected { "
        "   background-color: rgba(127, 255, 212, 0.5); "
        "} "
        );


    menuForOpenedBooks->setObjectName("menuForOpenedBooks");
    menuForOpenedBooks->setStyleSheet(
        "#menuForOpenedBooks { "
        "   background-color: black; "
        "   border-bottom: 1px solid gray; "
        "   border-left: 1px solid gray; "
        "   border-right: 1px solid gray; "
        "} "

        "#menuForOpenedBooks::item { "
        "   border-radius: 4px; "
        "   margin: 2px 4px; "
        "   padding: 2px 6px; "
        "} "
        "#menuForOpenedBooks::item:selected { "
        "   background-color: rgba(127, 255, 212, 0.5); "
        "   border: 1px solid rgba(127, 255, 212, 0.8); "
        "} "
        "#menuForOpenedBooks::item { "
        "   border-radius: 4px; "

        "} "
        "#menuForOpenedBooks::item:selected { "
        "   background-color: rgba(127, 255, 212, 0.5); "
        "   border: 1px solid rgba(127, 255, 212, 0.8); "
        "} "
        "DraggableLabel { "
        "   color: white; "
        "   padding: 1px 1px ; "
        "   border-radius: 8px; "
        "   margin: 0px 0px 2px 2px; "
        "   background-color: rgba(127, 255, 212, 0.5); "

        "} "
        "DraggableLabel:hover { "
        "   background-color: rgba(127, 255, 212, 0.75); "
        "   color: black; "
        "   border-radius: 8px; "
        "} "
        );

}
