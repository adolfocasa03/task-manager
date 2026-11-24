#ifndef TASKWIDGET_H
#define TASKWIDGET_H

#include <QWidget>
#include <QGroupBox>
#include <QCheckBox>
#include <QLineEdit>
#include <QToolButton>
#include <QHBoxLayout>
#include <QComboBox>
#include "./libs/font.h"

class taskwidget : public QWidget
{
    Q_OBJECT
public:
    enum class Priority { Low, Medium, High };

    explicit taskwidget(QWidget *parent = nullptr);
    void initTaskWidget();
    void onMinus();
    Priority priority() const;
    void setPriority(Priority priority);

signals:
    void removed();
    void priorityChanged(taskwidget::Priority priority);

private:
    QGroupBox* groupBox;
    QCheckBox* check;
    QLineEdit* name;
    QToolButton* minusBtn;
    QLineEdit* description;
    QComboBox* priorityCombo;
};

#endif // TASKWIDGET_H
