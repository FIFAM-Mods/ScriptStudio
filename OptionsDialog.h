#pragma once
#include <QtWidgets>
#include "Settings.h"

class OptionsDialog : public QDialog
{
public:
    OptionsDialog(Settings const &settings, QWidget *parent = nullptr);
    void applyTo(Settings &settings) const;

private:
    QFontComboBox *fontFamily;
    QSpinBox *fontSize;
    QCheckBox *lineNumbers;
};
