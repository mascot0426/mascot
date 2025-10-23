#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "math.h"
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);//把控件加载到窗口

    //键值对将键盘的数字与界面的数字按钮相关联
    digitBTNs={
            {Qt::Key_0,ui->btnNum0},
            {Qt::Key_1,ui->btnNum1},
            {Qt::Key_2,ui->btnNum2},
            {Qt::Key_3,ui->btnNum3},
            {Qt::Key_4,ui->btnNum4},
            {Qt::Key_5,ui->btnNum5},
            {Qt::Key_6,ui->btnNum6},
            {Qt::Key_7,ui->btnNum7},
            {Qt::Key_8,ui->btnNum8},
            {Qt::Key_9,ui->btnNum9},
           };
    operators_Binary = {
            {Qt::Key_Plus, ui->btnPlus},       // 键盘+ → 界面加号按钮
            {Qt::Key_Minus, ui->btnMinus},     // 键盘- → 界面减号按钮
            {Qt::Key_Asterisk, ui->btnMultiple},// 键盘* → 界面乘号按钮（假设按钮名为btnMultiple）
            {Qt::Key_Slash, ui->btnDivide}     // 键盘/ → 界面除号按钮（假设按钮名为btnDivide）
        };
    foreach(auto btn_num,digitBTNs){//遍历digitBTNs的HH每一个元素
            connect(btn_num,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    }
    foreach(auto btn_opt,operators_Binary){
            connect(btn_opt,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));
    }

/*
    connect(ui->btnNum0,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum1,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum2,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum3,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum4,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum5,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum6,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum7,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum8,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    connect(ui->btnNum9,SIGNAL(clicked()),this,SLOT(btnNumClicked()));
    //建立信号与槽的连接   信号发送者  信号  信号接收者（当前MainWindow） 槽函数
    connect(ui->btnMultiple,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));
    connect(ui->btnDivide,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));
    connect(ui->btnMinus,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));
    connect(ui->btnPlus,SIGNAL(clicked()),this,SLOT(btnBinaryOperatorClicked()));
*/
    connect(ui->btnPercentage,SIGNAL(clicked()),this,SLOT(btnUnaryOperatorClicked()));
    connect(ui->btnSqrt,SIGNAL(clicked()),this,SLOT(btnUnaryOperatorClicked()));
    connect(ui->btnSquare,SIGNAL(clicked()),this,SLOT(btnUnaryOperatorClicked()));
    connect(ui->btnReverse,SIGNAL(clicked()),this,SLOT(btnUnaryOperatorClicked()));

}

MainWindow::~MainWindow()
{
    delete ui;
}

QString MainWindow::calculation(bool *ok)
{
    double result=0;
    // 仅当有 2 个操作数和 1 个运算符时才计算
    if(operands.size()==2&&opcodes.size()>0){
        //取操作数
        double operand1=operands.front().toDouble();
        operands.pop_front();
        double operand2=operands.front().toDouble();
        operands.pop_front();
        //取操作符
        QString op=opcodes.front();
        opcodes.pop_front();
        if(op=="+"){
            result=operand1+operand2;
        }else if(op=="-"){
            result=operand1-operand2;
        }else if(op=="×"){
            result=operand1*operand2;
        }else if(op=="/"){
            // 新增：避免除数为零
             if (operand2 == 0) {
                ui->statusbar->showMessage("错误：除数不能为零");
                return "Error";
                }
            result=operand1/operand2;
        }

        //将结果存储计入下一次计算
        operands.push_back(QString :: number(result));
        ui->statusbar->showMessage(QString("operand is %1，opcode is %2").arg(operands.size()).arg(opcodes.size()));
    }else{
        ui->statusbar->showMessage(QString("operand is %1，opcode is %2").arg(operands.size()).arg(opcodes.size()));
    }
    return QString::number(result);

}

void MainWindow::btnNumClicked()
{
    QString digit = qobject_cast <QPushButton *> (sender())->text();
    if (digit == "0" && operand=="0"){
        operand="";
    }
    operand+=digit;
    ui->display->setText(operand);
}

void MainWindow::btnBinaryOperatorClicked()
{
    opcode = qobject_cast <QPushButton *> (sender())->text();
    if(operand != ""){
        operands.push_back(operand);
        operand="";
    }
    //关键修复：只要操作数数量 > 运算符数量，就记录运算符（避免连续点击运算符）
    // 避免连续点击运算符导致的错误（如1++2）
    if(opcodes.size()<operands.size()){
        opcodes.push_back(opcode);
    }
}


void MainWindow::on_btnPeriod_clicked()
{
    if(!operand.contains(".")){
        operand += qobject_cast <QPushButton *>(sender())->text();
        ui->display->setText(operand);
    }
}

void MainWindow::btnUnaryOperatorClicked()
{
    if(operand != ""){
        double result=operand.toDouble();
        operand = "";
        QString op = qobject_cast <QPushButton *>(sender())->text();
        if (op =="%")
            result=result/100.0;
        else if (op == "1/x")
            result=1.0/result;
        else if (op == "x^2")
            result *= result;
        else if (op == "√")
            result = sqrt(result);
         ui->display->setText(QString :: number(result));
    }

}


void MainWindow::on_btnDel_clicked()
{
    if(!operand.isEmpty()){
        operand = operand.left(operand.length()-1);
        ui->display->setText(operand);
    }
}


void MainWindow::on_pushButton_3_clicked() //清空
{
    operand.clear();
    operands.clear();
    opcodes.clear();
    ui->display->setText("");
}


void MainWindow::on_btnEqual_clicked()
{
    if(operand != ""){
        operands.push_back(operand);
        operand.clear();
    }
    QString result=calculation();
    //显示结果，并将结果赋值给 operand（用于连续计算）
    ui->display->setText(result);
    opcodes.clear();
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    foreach(auto btnKey, digitBTNs.keys()){//第二个值
        if(event->key()==btnKey)//获取当前按下的键盘键对应的枚举值（比如按下键盘上的 “1” 键，会返回Qt::Key_1）。
            digitBTNs[btnKey]->animateClick(100);
    }
    foreach(auto btnKey, operators_Binary.keys()){//第二个值
        if(event->key()==btnKey)//获取当前按下的键盘键对应的枚举值（比如按下键盘上的 “1” 键，会返回Qt::Key_1）。
            operators_Binary[btnKey]->animateClick(100);
    }

    foreach(auto btnKey, operators_Unary.keys()){//第二个值
        if(event->key()==btnKey)//获取当前按下的键盘键对应的枚举值（比如按下键盘上的 “1” 键，会返回Qt::Key_1）。
            operators_Unary[btnKey]->animateClick(100);
    }
}

