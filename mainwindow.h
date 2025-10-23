#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QStack>
#include <QKeyEvent>
#include <QDebug>
#include <QMap>
#include <QPushButton>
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
    QString operand; //操作数
    QString  opcode;//操作符
    QStack <QString> operands;
    QStack <QString> opcodes;
    QMap <int,QPushButton*> digitBTNs;
    QMap <int,QPushButton*> operators_Binary;
    QMap <int,QPushButton*> operators_Unary;
    QString calculation(bool *ok = NULL);
private slots:
    void btnNumClicked();
    void btnBinaryOperatorClicked();
    void on_btnPeriod_clicked();
    void btnUnaryOperatorClicked();
    void on_btnDel_clicked();
    void on_pushButton_3_clicked();
    void on_btnEqual_clicked();
    virtual void keyPressEvent(QKeyEvent * event);
private:
    Ui::MainWindow *ui;
    QLabel *statusMsglabel;
};
#endif // MAINWINDOW_H
