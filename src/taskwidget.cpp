#include "./libs/taskwidget.h"

taskwidget::taskwidget(QWidget *parent)
    : QWidget{parent}
{
    initTaskWidget();

    QHBoxLayout* groupBoxLayout = new QHBoxLayout(this);
    QFont name_font = Font::initFont(13,700);
    QFont description_font = Font::initFont(9,400);

    groupBoxLayout->addWidget(groupBox);
    groupBoxLayout->setContentsMargins(0,5,0,0);
    groupBox->setMinimumSize(320,120);

    name->setFont(name_font);
    name->setMaxLength(25);
    name->setStyleSheet("border: 0; background-color: rgb(38,38,38);");
    description->setFont(description_font);
    description->setMaxLength(30);
    description->setStyleSheet("color: rgb(142,142,142); background-color: rgb(38,38,38);" );

    minusBtn->setStyleSheet("border-radius: 4px; border: 1px solid rgb(59,59,59);");
    minusBtn->setIcon(QIcon(":/res/img/minus.svg"));
    minusBtn->setMaximumSize(25,25);
    minusBtn->setIconSize(QSize(25,25));

    priority->setCurrentText(QStringLiteral("Media"));
    priority->setMaximumWidth(105);
    priority->setStyleSheet(
        "QComboBox { color: rgb(220,220,220); background-color: rgb(38,38,38);"
        " border: 1px solid rgb(59,59,59); border-radius: 4px; padding: 3px 6px; }"
        "QComboBox QAbstractItemView { color: rgb(220,220,220);"
        " background-color: rgb(38,38,38); selection-background-color: rgb(70,70,70); }");

    QVBoxLayout* mainTaskLayout = new QVBoxLayout(groupBox);
    mainTaskLayout->setContentsMargins(10,8,10,8);
    mainTaskLayout->setSpacing(6);

    QHBoxLayout* titleLayout = new QHBoxLayout();
    titleLayout->addWidget(check);
    titleLayout->addWidget(name);
    mainTaskLayout->addLayout(titleLayout);
    mainTaskLayout->addWidget(description);

    QHBoxLayout* controlsLayout = new QHBoxLayout();
    controlsLayout->addWidget(priority);
    controlsLayout->addStretch();
    controlsLayout->addWidget(minusBtn);
    mainTaskLayout->addLayout(controlsLayout);

    connect(priority, &QComboBox::currentTextChanged, this, [this]() {
        updatePriorityStyle();
    });
    connect(name, &QLineEdit::textChanged, this, [this]() {
        updateSearchVisibility();
    });
    connect(description, &QLineEdit::textChanged, this, [this]() {
        updateSearchVisibility();
    });
    connect(minusBtn, &QToolButton::clicked, this, &taskwidget::onMinus);
    updatePriorityStyle();
}

void taskwidget::initTaskWidget() {
    groupBox = new QGroupBox(this);
    check = new QCheckBox(groupBox);
    name = new QLineEdit("New Task",groupBox);
    minusBtn = new QToolButton(groupBox);
    description = new QLineEdit("Task Description",groupBox);
    priority = new QComboBox(groupBox);
    priority->addItems({QStringLiteral("Bassa"), QStringLiteral("Media"), QStringLiteral("Alta")});
}

void taskwidget::onMinus() {
    emit removed();
    deleteLater();
}

void taskwidget::setSearchText(const QString& text) {
    searchText = text;
    updateSearchVisibility();
}

void taskwidget::updatePriorityStyle() {
    QString color;
    switch (priority->currentIndex()) {
    case 0:
        color = QStringLiteral("#4caf50");
        break;
    case 2:
        color = QStringLiteral("#f44336");
        break;
    default:
        color = QStringLiteral("#ff9800");
        break;
    }

    groupBox->setStyleSheet(
        QStringLiteral("QGroupBox { border: 1px solid rgb(52,52,52); "
                       "border-left: 5px solid %1; border-radius: 12px; "
                       "background-color: rgb(38,38,38); }").arg(color));
}

void taskwidget::updateSearchVisibility() {
    const bool matches = searchText.isEmpty()
        || name->text().contains(searchText, Qt::CaseInsensitive)
        || description->text().contains(searchText, Qt::CaseInsensitive);
    setVisible(matches);
}
