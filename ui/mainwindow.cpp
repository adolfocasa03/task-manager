#include "./libs/mainwindow.h"
#include "./ui_mainwindow.h"
#include "./libs/taskframe.h"
#include <QGroupBox>
#include <QToolButton>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->scrollArea->setStyleSheet("border: 0");

    searchEdit = new QLineEdit(this);
    searchEdit->setPlaceholderText(QStringLiteral("Cerca task..."));
    searchEdit->setClearButtonEnabled(true);
    searchEdit->setMaximumWidth(280);
    searchEdit->setStyleSheet(
        "QLineEdit { color: rgb(220,220,220); background-color: rgb(38,38,38);"
        " border: 1px solid rgb(59,59,59); border-radius: 5px; padding: 5px 8px; }");
    ui->toolBar->addWidget(searchEdit);
    connect(searchEdit, &QLineEdit::textChanged, this, &MainWindow::updateTaskSearch);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_actionAdd_Task_triggered()
{
    QHBoxLayout* lay = qobject_cast<QHBoxLayout*>(ui->scrollAreaWidgetContents->layout());
    TaskFrame* item = new TaskFrame;
    item->setMaximumWidth(380);
    item->setMinimumWidth(380);
    connect(item, &TaskFrame::taskCreated, this, [this](taskwidget* task) {
        task->setSearchText(searchEdit->text());
    });

    lay->addWidget(item);
}

void MainWindow::updateTaskSearch(const QString& text)
{
    const auto tasks = ui->scrollAreaWidgetContents->findChildren<taskwidget*>();
    for (taskwidget* task : tasks)
        task->setSearchText(text);
}
