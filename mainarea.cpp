#include "mainarea.h"


MainArea::MainArea(QWidget *parent)
    : QWidget(parent)
{
    pdfView = new QPdfView(this);
    pdfView->setPageMode(QPdfView::PageMode::MultiPage);
    pdfView->setPageSpacing(10);
    pdfView->hide();
    pdfView->setDocumentMargins(QMargins(0,0,0,0));
}


void MainArea::paintEvent(QPaintEvent * event)
{
    QPainter painter(this);
    painter.fillRect(QRect(0,0,this->width(),this->height()),QColor(0,0,0));
    pdfView->setPalette(QColor(99,109,119));
    painter.setPen(Qt::gray);
    painter.drawLine(0,0,0,this->height());
    painter.drawLine(this->width()-1,0,this->width()-1,this->height());
    if(!pdfView->isHidden()){
        pdfView->setGeometry(width()*0.15,0,width()*0.7,this->height());
    }
}
