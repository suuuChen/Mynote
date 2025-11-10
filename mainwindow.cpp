#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QLabel>
#include "aboutdialog.h"
#include "searchdialog.h"
#include "replacedialog.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QTextStream>
#include <QColorDialog>
#include <QFontDialog>
#include <QPainter>
#include <QTextBlock>
#include <QScrollBar>
#include "CodeEditor.h"


// MainWindow::MainWindow(QWidget *parent)
//     : QMainWindow(parent)
//     , ui(new Ui::MainWindow)
// {
//     ui->setupUi(this);

//     textChanged=false;
//     on_actionNew_triggered();




//     statusLable.setMaximumWidth(180);
//     statusLable.setText("length: " + QString::number(0) + "  lines: " + QString::number(1));
//     ui->statusbar->addPermanentWidget(&statusLable);


//     statusCursorLable.setMaximumWidth(180);
//     statusCursorLable.setText("Ln:" + QString::number(0) + "  Col:" + QString::number(1));
//     ui->statusbar->addPermanentWidget(&statusCursorLable);


//     QLabel *author = new QLabel(ui->statusbar);
//     author->setText(tr("陈栩姗"));
//     ui->statusbar->addPermanentWidget(author);

//     ui->actionCopy->setEnabled(false);
//     ui->actionUndo->setEnabled(false);
//     ui->actionCut->setEnabled(false);
//     ui->actionRedo->setEnabled(false);
//     ui->actionPaste->setEnabled(false);

//     QPlainTextEdit::LineWrapMode mode= ui->TextEdit->lineWrapMode();
//     if(mode==QTextEdit::NoWrap){
//         ui->TextEdit->setLineWrapMode(QPlainTextEdit::WidgetWidth);
//         ui->actionGoto->setChecked(false);
//     }else{
//         ui->TextEdit->setLineWrapMode(QPlainTextEdit::NoWrap);
//         ui->actionGoto->setChecked(true);
//     }


//     ui->actionStatus->setChecked(true);
//     ui->actionTool->setChecked(true);


// }

// MainWindow::~MainWindow()
// {
//     delete ui;
// }

// void MainWindow::on_actionAbout_triggered()
// {
//     AboutDialog dlg;
//     dlg.exec();
// }


// void MainWindow::on_actionFind_triggered()
// {
//     SearchDialog dlg;
//     dlg.exec();
// }


// void MainWindow::on_actionReplace_triggered()
// {
//     ReplaceDialog dlg(this,ui->TextEdit);
//     dlg.exec();
// }


// void MainWindow::on_actionNew_triggered()
// {

//     if(!userEditConfirmed())
//         return;

//     filePath="";
//     ui->TextEdit->clear();
//     this->setWindowTitle(tr("新建文本文件-编辑器"));

//     textChanged=false;
// }


// void MainWindow::on_actionOpen_triggered()
// {

//     if(!userEditConfirmed())
//         return;
//     QString filename = QFileDialog::getOpenFileName(this,"打开文件",".",tr("Text files (*.txt);;All(*.*)"));
//     QFile file(filename);
//     if(!file.open(QFile::ReadOnly | QFile::Text)){
//         QMessageBox::warning(this,"..","打开文件失败");
//         return;
//     }
//     filePath=filename;
//     QTextStream in(&file);
//     QString text=in.readAll();
//     ui->TextEdit->insertPlainText(text);
//     file.close();

//     this->setWindowTitle(QFileInfo(filename).absoluteFilePath());

//     textChanged=false;
// }


// void MainWindow::on_actionSave_triggered()
// {
//     if(filePath==""){
//         QString filename = QFileDialog::getSaveFileName(this,"保存文件",".",tr("Text files (*.txt)"));
//         QFile file(filename);
//         if(!file.open(QFile::WriteOnly | QFile::Text)){
//             QMessageBox::warning(this,"..","打开保存文件失败");
//             return;

//         }
//         file.close();
//         filePath=filename;
//     }
//     QFile file(filePath);
//     if(!file.open(QFile::WriteOnly | QFile::Text)){
//         QMessageBox::warning(this,"..","打开保存文件失败");
//         return;

//     }



//     QTextStream out(&file);
//     QString text=ui->TextEdit->toPlainText();
//     out<<text;
//     file.flush();
//     file.close();

//     this->setWindowTitle(QFileInfo(filePath).absoluteFilePath());

//     textChanged=false;
// }


// void MainWindow::on_actionSaveas_triggered()
// {
//     QString filename = QFileDialog::getSaveFileName(this,"保存文件",".",tr("Text files (*.txt)"));
//     QFile file(filename);
//     if(!file.open(QFile::WriteOnly | QFile::Text)){
//         QMessageBox::warning(this,"..","打开保存文件失败");
//         return;

//     }
//     filePath=filename;
//     QTextStream out(&file);
//     QString text=ui->TextEdit->toPlainText();
//     out<<text;
//     file.flush();
//     file.close();

//     this->setWindowTitle(QFileInfo(filePath).absoluteFilePath());


// }


// void MainWindow::on_TextEdit_textChanged()
// {
//     if(!textChanged){
//         this->setWindowTitle("*"+ this->windowTitle());
//         textChanged=true;
//     }
//     statusLable.setText("length: "+QString::number(ui->TextEdit->toPlainText().length())+
//                         "  lines: "+QString::number(ui->TextEdit->document()->lineCount()));
// }

// bool MainWindow::userEditConfirmed()
// {
//     if(textChanged){
//         QString path=(filePath !="")? filePath:"无标题.txt";

//         QMessageBox msg(this);
//         msg.setIcon(QMessageBox::Question);
//         msg.setWindowTitle("...");
//         msg.setWindowFlag(Qt::Drawer);
//         msg.setText(QString("是否将更改保存到\n")+"\""+path+"\"?");
//         msg.setStandardButtons(QMessageBox::Yes |QMessageBox::No |QMessageBox::Cancel);

//         int r=msg.exec();
//         switch (r) {
//         case QMessageBox::Yes:
//             on_actionSave_triggered();
//             break;
//         case QMessageBox::No:
//             textChanged=false;
//             break;
//         case QMessageBox::Cancel:
//             return false;
//             break;

//         }


//     }
//     return true;

// }

// void MainWindow::on_actionUndo_triggered()
// {
//     ui->TextEdit->undo();
// }


// void MainWindow::on_actionRedo_triggered()
// {
//     ui->TextEdit->redo();
// }


// void MainWindow::on_actionCut_triggered()
// {
//     ui->TextEdit->cut();
//     ui->actionPaste->setEnabled(true);

// }


// void MainWindow::on_actionCopy_triggered()
// {
//     ui->TextEdit->copy();
//     ui->actionPaste->setEnabled(true);
// }


// void MainWindow::on_actionPaste_triggered()
// {
//     ui->TextEdit->paste();
// }


// void MainWindow::on_actionSelectAll_triggered()
// {
//     ui->TextEdit->selectAll();
// }


// void MainWindow::on_TextEdit_undoAvailable(bool b)
// {
//     ui->actionUndo->setEnabled(b);
// }


// void MainWindow::on_TextEdit_copyAvailable(bool b)
// {
//     ui->actionCopy->setEnabled(b);
//     ui->actionCut->setEnabled(b);
// }


// void MainWindow::on_TextEdit_redoAvailable(bool b)
// {
//     ui->actionRedo->setEnabled(b);
// }


// void MainWindow::on_actionFontColor_2_triggered()
// {
//     QColor color=QColorDialog::getColor(Qt::black,this,"选择颜色");
//     if(color.isValid()){
//         ui->TextEdit->setStyleSheet(QString("QPlainTextEdit {color:%1}").arg(color.name()));
//     }
// }



// void MainWindow::on_actionBackColor_triggered()
// {
//     QColor color=QColorDialog::getColor(Qt::black,this,"选择颜色");
//     if(color.isValid()){
//         ui->TextEdit->setStyleSheet(QString("QPlainTextEdit {background-color:%1}").arg(color.name()));
//     }
// }


// void MainWindow::on_actionGoto_triggered()
// {
//     QPlainTextEdit::LineWrapMode mode= ui->TextEdit->lineWrapMode();
//     if(mode==QTextEdit::NoWrap){
//         ui->TextEdit->setLineWrapMode(QPlainTextEdit::WidgetWidth);
//         ui->actionGoto->setChecked(true);
//     }else{
//         ui->TextEdit->setLineWrapMode(QPlainTextEdit::NoWrap);
//         ui->actionGoto->setChecked(false);
//     }

// }


// void MainWindow::on_actionFBack_triggered()
// {

// }


// void MainWindow::on_actionFont_triggered()
// {
//     bool ok=false;
//     QFont font=QFontDialog::getFont(&ok,this);
//     if(ok)
//         ui->TextEdit->setFont(font);
// }


// void MainWindow::on_actionStatus_triggered()
// {
//     bool visiable=ui->statusbar->isVisible();
//     ui->statusbar->setVisible(!visiable);
//     ui->actionStatus->setChecked(!visiable);
// }


// void MainWindow::on_actionTool_triggered()
// {
//     bool visiable=ui->toolBar->isVisible();
//     ui->toolBar->setVisible(!visiable);
//     ui->actionTool->setChecked(!visiable);
// }


// void MainWindow::on_actionExit_triggered()
// {
//     if(userEditConfirmed())
//         exit(0);
// }


// void MainWindow::on_TextEdit_cursorPositionChanged()
// {

//     int col=0;
//     int ln=0;
//     int flg=-1;
//     int pos= ui->TextEdit->textCursor().position();

//     QString text=ui->TextEdit->toPlainText();
//     for (int i = 0; i < pos; i++) {
//         if(text[i]=='\n'){
//             ln ++;
//             flg=i;
//         }
//     }
//     flg++;
//     col=pos-flg;
//     statusLable.setText("ln: "+QString::number(ln+1)+
//                         "  col: "+QString::number(col+1));
// }



#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "CodeEditor.h"  // 添加这行
#include <QLabel>
#include "aboutdialog.h"
#include "searchdialog.h"
#include "replacedialog.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QTextStream>
#include <QColorDialog>
#include <QFontDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 删除或替换原来的TextEdit
    // 首先从布局中移除原来的TextEdit
    if (ui->TextEdit) {
        ui->TextEdit->setParent(nullptr);
        delete ui->TextEdit;
    }

    // 创建CodeEditor实例
    textEdit = new CodeEditor(this);

    // 将CodeEditor设置为中央部件
    setCentralWidget(textEdit);

    textChanged = false;
    on_actionNew_triggered();

    // 连接信号和槽 - 使用textEdit而不是ui->TextEdit
    connect(textEdit, &QPlainTextEdit::textChanged, this, &MainWindow::on_TextEdit_textChanged);
    connect(textEdit, &QPlainTextEdit::cursorPositionChanged, this, &MainWindow::on_TextEdit_cursorPositionChanged);
    connect(textEdit, &QPlainTextEdit::undoAvailable, this, &MainWindow::on_TextEdit_undoAvailable);
    connect(textEdit, &QPlainTextEdit::redoAvailable, this, &MainWindow::on_TextEdit_redoAvailable);
    connect(textEdit, &QPlainTextEdit::copyAvailable, this, &MainWindow::on_TextEdit_copyAvailable);

    statusLable.setMaximumWidth(180);
    statusLable.setText("length: " + QString::number(0) + "  lines: " + QString::number(1));
    ui->statusbar->addPermanentWidget(&statusLable);

    statusCursorLable.setMaximumWidth(180);
    statusCursorLable.setText("Ln:" + QString::number(0) + "  Col:" + QString::number(1));
    ui->statusbar->addPermanentWidget(&statusCursorLable);

    QLabel *author = new QLabel(ui->statusbar);
    author->setText(tr("陈栩姗"));
    ui->statusbar->addPermanentWidget(author);

    ui->actionCopy->setEnabled(false);
    ui->actionUndo->setEnabled(false);
    ui->actionCut->setEnabled(false);
    ui->actionRedo->setEnabled(false);
    ui->actionPaste->setEnabled(false);

    // 使用textEdit而不是ui->TextEdit
    QPlainTextEdit::LineWrapMode mode = textEdit->lineWrapMode();
    if(mode == QPlainTextEdit::NoWrap){
        textEdit->setLineWrapMode(QPlainTextEdit::WidgetWidth);
        ui->actionGoto->setChecked(false);
    } else {
        textEdit->setLineWrapMode(QPlainTextEdit::NoWrap);
        ui->actionGoto->setChecked(true);
    }

    ui->actionStatus->setChecked(true);
    ui->actionTool->setChecked(true);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// 修改所有使用文本编辑器的地方，将 ui->TextEdit 改为 textEdit

void MainWindow::on_actionAbout_triggered()
{
    AboutDialog dlg;
    dlg.exec();
}

void MainWindow::on_actionFind_triggered()
{
    SearchDialog dlg;
    dlg.exec();
}

void MainWindow::on_actionReplace_triggered()
{
    ReplaceDialog dlg(this, textEdit);  // 改为 textEdit
    dlg.exec();
}

void MainWindow::on_actionNew_triggered()
{
    if(!userEditConfirmed())
        return;

    filePath = "";
    textEdit->clear();  // 改为 textEdit
    this->setWindowTitle(tr("新建文本文件-编辑器"));
    textChanged = false;
}

void MainWindow::on_actionOpen_triggered()
{
    if(!userEditConfirmed())
        return;

    QString filename = QFileDialog::getOpenFileName(this, "打开文件", ".", tr("Text files (*.txt);;All(*.*)"));
    QFile file(filename);
    if(!file.open(QFile::ReadOnly | QFile::Text)){
        QMessageBox::warning(this, "..", "打开文件失败");
        return;
    }
    filePath = filename;
    QTextStream in(&file);
    QString text = in.readAll();
    textEdit->setPlainText(text);  // 改为 textEdit
    file.close();

    this->setWindowTitle(QFileInfo(filename).absoluteFilePath());
    textChanged = false;
}

void MainWindow::on_actionSave_triggered()
{
    if(filePath == ""){
        QString filename = QFileDialog::getSaveFileName(this, "保存文件", ".", tr("Text files (*.txt)"));
        QFile file(filename);
        if(!file.open(QFile::WriteOnly | QFile::Text)){
            QMessageBox::warning(this, "..", "打开保存文件失败");
            return;
        }
        file.close();
        filePath = filename;
    }

    QFile file(filePath);
    if(!file.open(QFile::WriteOnly | QFile::Text)){
        QMessageBox::warning(this, "..", "打开保存文件失败");
        return;
    }

    QTextStream out(&file);
    QString text = textEdit->toPlainText();  // 改为 textEdit
    out << text;
    file.flush();
    file.close();

    this->setWindowTitle(QFileInfo(filePath).absoluteFilePath());
    textChanged = false;
}

void MainWindow::on_actionSaveas_triggered()
{
    QString filename = QFileDialog::getSaveFileName(this, "保存文件", ".", tr("Text files (*.txt)"));
    QFile file(filename);
    if(!file.open(QFile::WriteOnly | QFile::Text)){
        QMessageBox::warning(this, "..", "打开保存文件失败");
        return;
    }
    filePath = filename;
    QTextStream out(&file);
    QString text = textEdit->toPlainText();  // 改为 textEdit
    out << text;
    file.flush();
    file.close();

    this->setWindowTitle(QFileInfo(filePath).absoluteFilePath());
}

void MainWindow::on_TextEdit_textChanged()
{
    if(!textChanged){
        this->setWindowTitle("*" + this->windowTitle());
        textChanged = true;
    }
    statusLable.setText("length: " + QString::number(textEdit->toPlainText().length()) +  // 改为 textEdit
                        "  lines: " + QString::number(textEdit->document()->lineCount()));  // 改为 textEdit
}

bool MainWindow::userEditConfirmed()
{
    if(textChanged){
        QString path = (filePath != "") ? filePath : "无标题.txt";

        QMessageBox msg(this);
        msg.setIcon(QMessageBox::Question);
        msg.setWindowTitle("...");
        msg.setWindowFlag(Qt::Drawer);
        msg.setText(QString("是否将更改保存到\n") + "\"" + path + "\"?");
        msg.setStandardButtons(QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);

        int r = msg.exec();
        switch (r) {
        case QMessageBox::Yes:
            on_actionSave_triggered();
            break;
        case QMessageBox::No:
            textChanged = false;
            break;
        case QMessageBox::Cancel:
            return false;
            break;
        }
    }
    return true;
}

void MainWindow::on_actionUndo_triggered()
{
    textEdit->undo();  // 改为 textEdit
}

void MainWindow::on_actionRedo_triggered()
{
    textEdit->redo();  // 改为 textEdit
}

void MainWindow::on_actionCut_triggered()
{
    textEdit->cut();  // 改为 textEdit
    ui->actionPaste->setEnabled(true);
}

void MainWindow::on_actionCopy_triggered()
{
    textEdit->copy();  // 改为 textEdit
    ui->actionPaste->setEnabled(true);
}

void MainWindow::on_actionPaste_triggered()
{
    textEdit->paste();  // 改为 textEdit
}

void MainWindow::on_actionSelectAll_triggered()
{
    textEdit->selectAll();  // 改为 textEdit
}

void MainWindow::on_TextEdit_undoAvailable(bool b)
{
    ui->actionUndo->setEnabled(b);
}

void MainWindow::on_TextEdit_copyAvailable(bool b)
{
    ui->actionCopy->setEnabled(b);
    ui->actionCut->setEnabled(b);
}

void MainWindow::on_TextEdit_redoAvailable(bool b)
{
    ui->actionRedo->setEnabled(b);
}

void MainWindow::on_actionFontColor_2_triggered()
{
    QColor color = QColorDialog::getColor(Qt::black, this, "选择颜色");
    if(color.isValid()){
        textEdit->setStyleSheet(QString("QPlainTextEdit {color:%1}").arg(color.name()));  // 改为 textEdit
    }
}

void MainWindow::on_actionBackColor_triggered()
{
    QColor color = QColorDialog::getColor(Qt::black, this, "选择颜色");
    if(color.isValid()){
        textEdit->setStyleSheet(QString("QPlainTextEdit {background-color:%1}").arg(color.name()));  // 改为 textEdit
    }
}

void MainWindow::on_actionGoto_triggered()
{
    QPlainTextEdit::LineWrapMode mode = textEdit->lineWrapMode();  // 改为 textEdit
    if(mode == QPlainTextEdit::NoWrap){
        textEdit->setLineWrapMode(QPlainTextEdit::WidgetWidth);  // 改为 textEdit
        ui->actionGoto->setChecked(true);
    } else {
        textEdit->setLineWrapMode(QPlainTextEdit::NoWrap);  // 改为 textEdit
        ui->actionGoto->setChecked(false);
    }
}

void MainWindow::on_actionFont_triggered()
{
    bool ok = false;
    QFont font = QFontDialog::getFont(&ok, this);
    if(ok)
        textEdit->setFont(font);  // 改为 textEdit
}

void MainWindow::on_actionStatus_triggered()
{
    bool visiable = ui->statusbar->isVisible();
    ui->statusbar->setVisible(!visiable);
    ui->actionStatus->setChecked(!visiable);
}

void MainWindow::on_actionTool_triggered()
{
    bool visiable = ui->toolBar->isVisible();
    ui->toolBar->setVisible(!visiable);
    ui->actionTool->setChecked(!visiable);
}

void MainWindow::on_actionExit_triggered()
{
    if(userEditConfirmed())
        exit(0);
}

void MainWindow::on_TextEdit_cursorPositionChanged()
{
    int col = 0;
    int ln = 0;
    int flg = -1;
    int pos = textEdit->textCursor().position();  // 改为 textEdit

    QString text = textEdit->toPlainText();  // 改为 textEdit
    for (int i = 0; i < pos; i++) {
        if(text[i] == '\n'){
            ln++;
            flg = i;
        }
    }
    flg++;
    col = pos - flg;
    statusCursorLable.setText("Ln:" + QString::number(ln + 1) + "  Col:" + QString::number(col + 1));
}

// 添加这个函数（如果UI中有这个动作但缺少实现）
void MainWindow::on_actionFBack_triggered()
{
    // 这里可以添加字体背景色的实现
}





























