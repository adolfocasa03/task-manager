#include "./libs/mainwindow.h"
#include "./ui_mainwindow.h"
#include "./libs/taskframe.h"
#include <QGroupBox>
#include <QToolButton>
#include <QComboBox>
#include <QFrame>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QPlainTextEdit>
#include <QVBoxLayout>
#include <QToolBar>
#include <QStyle>

namespace {
bool taskMatches(TaskFrame *task, const QString &query)
{
    if (query.isEmpty())
        return true;

    const auto labels = task->findChildren<QLabel *>();
    for (QLabel *label : labels) {
        if (label->text().contains(query, Qt::CaseInsensitive))
            return true;
    }
    const auto edits = task->findChildren<QLineEdit *>();
    for (QLineEdit *edit : edits) {
        if (edit->text().contains(query, Qt::CaseInsensitive))
            return true;
    }
    const auto textEdits = task->findChildren<QTextEdit *>();
    for (QTextEdit *edit : textEdits) {
        if (edit->toPlainText().contains(query, Qt::CaseInsensitive))
            return true;
    }
    const auto plainTextEdits = task->findChildren<QPlainTextEdit *>();
    for (QPlainTextEdit *edit : plainTextEdits) {
        if (edit->toPlainText().contains(query, Qt::CaseInsensitive))
            return true;
    }
    return false;
}

void setTaskPriorityStyle(TaskFrame *task, const QString &priority)
{
    task->setProperty("taskPriority", priority);
    task->setStyleSheet(task->styleSheet()
        + "TaskFrame[taskPriority=\"bassa\"] { border-left: 5px solid #4caf50; }"
          "TaskFrame[taskPriority=\"media\"] { border-left: 5px solid #ff9800; }"
          "TaskFrame[taskPriority=\"alta\"] { border-left: 5px solid #f44336; }");
    task->style()->unpolish(task);
    task->style()->polish(task);
    task->update();
}
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->scrollArea->setStyleSheet("border: 0");

    QToolBar *searchBar = addToolBar(tr("Ricerca"));
    searchBar->setObjectName("taskSearchToolbar");
    QLineEdit *search = new QLineEdit(searchBar);
    search->setPlaceholderText(tr("Cerca task..."));
    searchBar->addWidget(search);
    connect(search, &QLineEdit::textChanged, this, [this](const QString &query) {
        const auto tasks = centralWidget()->findChildren<TaskFrame *>();
        for (TaskFrame *task : tasks)
            task->setVisible(taskMatches(task, query));
    });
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

    if (!lay)
        return;

    // Keep the task title visually distinct while leaving its description intact.
    const auto labels = item->findChildren<QLabel *>();
    if (!labels.isEmpty()) {
        QFont titleFont = labels.first()->font();
        titleFont.setBold(true);
        labels.first()->setFont(titleFont);
    }

    QHBoxLayout *controls = new QHBoxLayout;
    QComboBox *priority = new QComboBox(item);
    priority->addItems({tr("Bassa"), tr("Media"), tr("Alta")});
    priority->setCurrentIndex(1);
    priority->setObjectName("taskPriority");
    controls->addWidget(priority);

    // Reuse a task's existing delete button where possible, retaining its connection.
    QAbstractButton *deleteButton = nullptr;
    const auto buttons = item->findChildren<QAbstractButton *>();
    for (QAbstractButton *button : buttons) {
        const QString text = button->text().toLower();
        if (text.contains("delete") || text.contains("remove") || text.contains("elimina")
            || text == "×" || text == "x") {
            deleteButton = button;
            break;
        }
    }
    if (!deleteButton) {
        QPushButton *button = new QPushButton(tr("Elimina"), item);
        deleteButton = button;
        connect(button, &QPushButton::clicked, item, [item]() { item->deleteLater(); });
    }
    controls->addWidget(deleteButton);

    QVBoxLayout *taskLayout = qobject_cast<QVBoxLayout *>(item->layout());
    if (!taskLayout) {
        taskLayout = new QVBoxLayout(item);
    }
    taskLayout->addLayout(controls);

    connect(priority, &QComboBox::currentTextChanged, item,
            [item](const QString &value) { setTaskPriorityStyle(item, value.toLower()); });
    setTaskPriorityStyle(item, QStringLiteral("media"));

    lay->addWidget(item);
}
