#include "draggablelabel.h"
#include "mainwindow.h"



DraggableLabel::DraggableLabel(const QString &text, QWidget *parent)
    : QLabel(text, parent) {
    setMouseTracking(true);
    setAcceptDrops(true);
}

void DraggableLabel::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        m_dragStartPosition = event->pos();
    }
}

void DraggableLabel::mouseDoubleClickEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        QWidget* temp = this->window();
        MainWindow* mainWindow = dynamic_cast<MainWindow*>(temp);
        for(auto book : mainWindow->listOfOpenBooks){
            if(this->fullPath == book->fullPath){
                mainWindow->listOfOpenBooks.removeOne(this);
                mainWindow->selected = nullptr;
                mainWindow->pdfDoc->close();
                mainWindow->modelforChapters->clear();
                mainWindow->labelCount--;
                mainWindow->mArea->pdfView->hide();
                delete this;

                break;
            }
        }

    }
}


void DraggableLabel::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        if ((event->pos() - m_dragStartPosition).manhattanLength() < QApplication::startDragDistance()) {
            QWidget* temp = this->window();
            MainWindow* mainWindow = dynamic_cast<MainWindow*>(temp);
            if(mainWindow->selected != nullptr){
                mainWindow->selected->setStyleSheet(
                    "   color: white; "
                    "   padding: 1px 1px ; "
                    "   border-radius: 8px; "
                    "   margin: 0px 0px 2px 2px; "
                    "   background-color: rgba(127, 255, 212, 0.5); "
                    "   :hover { "
                    "       background-color: rgba(127, 255, 212, 0.75); "
                    "       color: white; "
                    "       border-radius: 8px; "
                    "   } "
                    );
            }
            if(mainWindow->selected != this){
                mainWindow->modelforChapters->clear();
                mainWindow->pdfDoc->load(this->fullPath);
                mainWindow->chaptersAndNumbers.clear();
                mainWindow->setBookmarks(mainWindow->bookChapterModel->index(0,0),mainWindow->bookChapterModel->index(0,0),nullptr,nullptr);
                mainWindow->mArea->pdfView->show();
            }
                mainWindow->selected = this;
                this->setStyleSheet(
                "   background-color: rgba(127, 255, 212, 0.75); "
                "   color: white; "
                "   border-radius: 8px; } ");
        }
    }
}

void DraggableLabel::mouseMoveEvent(QMouseEvent *event)
{
    if (!(event->buttons() & Qt::LeftButton))
    {
        return;
    }

    if ((event->pos() - m_dragStartPosition).manhattanLength() < QApplication::startDragDistance())
    {
        return;
    }
    QDrag *drag = new QDrag(this);
    QMimeData *mimeData = new QMimeData();
    mimeData->setData("bookLabels", this->text().toUtf8());
    drag->setMimeData(mimeData);
    QPixmap pixmap(size());
    pixmap.fill(Qt::transparent);
    render(&pixmap, QPoint(), QRegion(), RenderFlags(DrawChildren));
    drag->setPixmap(pixmap);
    drag->setHotSpot(event->pos());
    this->hide();
    Qt::DropAction dropAction = drag->exec(Qt::MoveAction);
    if (dropAction == Qt::IgnoreAction || dropAction == Qt::MoveAction) {
        this->show();
    }
    delete drag;
}

void DraggableLabel::dragEnterEvent(QDragEnterEvent *event)
{

    if (event->mimeData()->hasFormat("bookLabels"))
    {
        event->accept();
    } else {
        event->ignore();
    }
}

void DraggableLabel::dropEvent(QDropEvent *event)
{
    if (event->mimeData()->hasFormat("bookLabels")) {
        DraggableLabel* sourceLabel = qobject_cast<DraggableLabel*>(event->source());
        if (sourceLabel) {
            QWidget* temp = this->window();
            MainWindow* mainWindow = dynamic_cast<MainWindow*>(temp);
            QString incomingText = sourceLabel->text();
            QString currentText = this->text();
            QString tempString = sourceLabel->fullPath;
            sourceLabel->fullPath = this->fullPath;
            this->fullPath = tempString;
            this->setText(incomingText);
            sourceLabel->setText(currentText);
            if (mainWindow && mainWindow->selected == this) {
                mainWindow->selected = sourceLabel;
                sourceLabel->setStyleSheet(
                    "   background-color: rgba(127, 255, 212, 0.75); "
                    "   color: white; "
                    "   border-radius: 8px; "
                    );
                this->setStyleSheet(
                    "   color: white; "
                    "   padding: 1px 1px ; "
                    "   border-radius: 8px; "
                    "   margin: 0px 0px 2px 2px; "
                    "   background-color: rgba(127, 255, 212, 0.5); "
                    "   :hover { "
                    "       background-color: rgba(127, 255, 212, 0.75); "
                    "       color: white; "
                    "       border-radius: 8px; "
                    "   } "
                    );

            } else if (mainWindow && mainWindow->selected == sourceLabel) {
                mainWindow->selected = this;
                this->setStyleSheet(
                    "   background-color: rgba(127, 255, 212, 0.75); "
                    "   color: white; "
                    "   border-radius: 8px; "
                    );
                sourceLabel->setStyleSheet(
                    "   color: white; "
                    "   padding: 1px 1px ; "
                    "   border-radius: 8px; "
                    "   margin: 0px 0px 2px 2px; "
                    "   background-color: rgba(127, 255, 212, 0.5); "
                    "   :hover { "
                    "       background-color: rgba(127, 255, 212, 0.75); "
                    "       color: white; "
                    "       border-radius: 8px; "
                    "   } "
                    );
            }
            event->acceptProposedAction();
        }
    } else {
        event->ignore();
    }
}
