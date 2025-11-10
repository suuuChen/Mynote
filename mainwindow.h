#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>


// 前向声明
class CodeEditor;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();




private slots:
    void on_actionAbout_triggered();

    void on_actionFind_triggered();

    void on_actionReplace_triggered();

    void on_actionNew_triggered();

    void on_actionOpen_triggered();

    void on_actionSave_triggered();

    void on_actionSaveas_triggered();

    void on_TextEdit_textChanged();

    void on_actionUndo_triggered();

    void on_actionRedo_triggered();

    void on_actionCut_triggered();

    void on_actionCopy_triggered();

    void on_actionPaste_triggered();

    void on_actionSelectAll_triggered();

    void on_TextEdit_undoAvailable(bool b);

    void on_TextEdit_copyAvailable(bool b);

    void on_TextEdit_redoAvailable(bool b);

    void on_actionFontColor_2_triggered();

    void on_actionFBack_triggered();



    void on_actionBackColor_triggered();

    void on_actionGoto_triggered();

    void on_actionFont_triggered();

    void on_actionStatus_triggered();

    void on_actionTool_triggered();

    void on_actionExit_triggered();

    void on_TextEdit_cursorPositionChanged();



private:
    Ui::MainWindow *ui;


    QLabel statusCursorLable;
    QLabel statusLable;

    QString filePath;
    bool textChanged;
    bool userEditConfirmed();


    // 添加这一行
    CodeEditor *textEdit;


};
#endif // MAINWINDOW_H
