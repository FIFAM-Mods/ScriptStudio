#pragma once
#include <QtWidgets/QDialog>
#include "ui_FlagCalculator.h"

class FlagCalculatorDialog : public QDialog
{
    Q_OBJECT

public:
    FlagCalculatorDialog(QWidget *parent = Q_NULLPTR);
    void Recalc();
private:
    Ui::flagCalculatorDlg ui;
};
