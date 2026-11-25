#ifndef TASKWIDGET_H
#define TASKWIDGET_H

#include <QWidget>
#include <QGroupBox>
#include <QCheckBox>
#include <QLineEdit>
#include <QToolButton>
#include <QComboBox>
#include <QHBoxLayout>
#include "./libs/font.h"

class taskwidget : public QWidget
{
    Q_OBJECT
public:
    explicit taskwidget(QWidget *parent = nullptr);
    void initTaskWidget();
    void onMinus();
    void setSearchText(const QString& text);

signals:
    void removed();

private:
    void updatePriorityStyle();
    void updateSearchVisibility();

    QGroupBox* groupBox;
    QCheckBox* check;
    QLineEdit* name;
    QToolButton* minusBtn;
    QLineEdit* description;
    QComboBox* priority;
    QString searchText;
};

#endif // TASKWIDGET_H
