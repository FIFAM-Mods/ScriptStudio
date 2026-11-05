#include "OptionsDialog.h"

OptionsDialog::OptionsDialog(Settings const &settings, QWidget *parent) : QDialog(parent) {
    setWindowTitle("Options");
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    fontFamily = new QFontComboBox(this);
    fontFamily->setCurrentFont(QFont(settings.fontFamily));

    fontSize = new QSpinBox(this);
    fontSize->setRange(6, 72);
    fontSize->setValue(settings.fontSize);

    lineNumbers = new QCheckBox("Show line numbers", this);
    lineNumbers->setChecked(settings.showLineNumbers);

    auto form = new QFormLayout;
    form->addRow("Font:", fontFamily);
    form->addRow("Font size:", fontSize);
    form->addRow(lineNumbers);

    auto buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(buttons);
}

void OptionsDialog::applyTo(Settings &settings) const {
    settings.fontFamily = fontFamily->currentFont().family();
    settings.fontSize = fontSize->value();
    settings.showLineNumbers = lineNumbers->isChecked();
}
