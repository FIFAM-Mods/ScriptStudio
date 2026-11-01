#include "FlagCalculatorDialog.h"
#include "Utils.h"
#include "FifamTypes.h"
#include <QClipboard>

FlagCalculatorDialog::FlagCalculatorDialog(QWidget *parent) : QDialog(parent, Qt::WindowSystemMenuHint | Qt::WindowTitleHint | Qt::WindowCloseButtonHint) {
    ui.setupUi(this);

    connect(ui.cmb_1, (void (QComboBox:: *)(int)) & QComboBox::currentIndexChanged, [=](int) { Recalc(); });
    connect(ui.cmb_2, (void (QComboBox:: *)(int)) & QComboBox::currentIndexChanged, [=](int) { Recalc(); });
    connect(ui.cmb_3, (void (QComboBox:: *)(int)) & QComboBox::currentIndexChanged, [=](int) { Recalc(); });
    connect(ui.cmb_4, (void (QComboBox:: *)(int)) & QComboBox::currentIndexChanged, [=](int) { Recalc(); });
    connect(ui.cmb_5, (void (QComboBox:: *)(int)) & QComboBox::currentIndexChanged, [=](int) { Recalc(); });
    connect(ui.cmb_6, (void (QComboBox:: *)(int)) & QComboBox::currentIndexChanged, [=](int) { Recalc(); });
    connect(ui.cmb_7, (void (QComboBox:: *)(int)) & QComboBox::currentIndexChanged, [=](int) { Recalc(); });
    connect(ui.cmb_8, (void (QComboBox:: *)(int)) & QComboBox::currentIndexChanged, [=](int) { Recalc(); });
    connect(ui.cmb_9, (void (QComboBox:: *)(int)) & QComboBox::currentIndexChanged, [=](int) { Recalc(); });
    connect(ui.cmb_10, (void (QComboBox:: *)(int)) & QComboBox::currentIndexChanged, [=](int) { Recalc(); });
    connect(ui.cmb_11, (void (QComboBox:: *)(int)) & QComboBox::currentIndexChanged, [=](int) { Recalc(); });
    connect(ui.cmb_12, (void (QComboBox:: *)(int)) & QComboBox::currentIndexChanged, [=](int) { Recalc(); });
    connect(ui.cmb_13, (void (QComboBox:: *)(int)) & QComboBox::currentIndexChanged, [=](int) { Recalc(); });
    connect(ui.cmb_14, (void (QComboBox:: *)(int)) & QComboBox::currentIndexChanged, [=](int) { Recalc(); });
    connect(ui.cmb_15, (void (QComboBox:: *)(int)) & QComboBox::currentIndexChanged, [=](int) { Recalc(); });
    connect(ui.chk1, &QCheckBox::stateChanged, [=](int) { Recalc(); });
    connect(ui.chk2, &QCheckBox::stateChanged, [=](int) { Recalc(); });
    connect(ui.chk3, &QCheckBox::stateChanged, [=](int) { Recalc(); });
    connect(ui.btnCopyTransferFlags, &QPushButton::clicked, [=](bool) { QApplication::clipboard()->setText(ui.lneTransferFlags->text()); });
    connect(ui.btnCopyLoanFlags, &QPushButton::clicked, [=](bool) { QApplication::clipboard()->setText(ui.lneLoanFlags->text()); });
    connect(ui.btnCopyOtherFlags, &QPushButton::clicked, [=](bool) { QApplication::clipboard()->setText(ui.lneOtherFlags->text()); });
    connect(ui.btnCopyTransferFlagsLine, &QPushButton::clicked, [=](bool) { QApplication::clipboard()->setText("transferflags " + ui.lneTransferFlags->text()); });
    connect(ui.btnCopyLoanFlagsLine, &QPushButton::clicked, [=](bool) { QApplication::clipboard()->setText("loanflags " + ui.lneLoanFlags->text()); });
    connect(ui.btnCopyOtherFlagsLine, &QPushButton::clicked, [=](bool) { QApplication::clipboard()->setText("otherflags " + ui.lneOtherFlags->text()); });
    connect(ui.btnCopyAll, &QPushButton::clicked, [=](bool) { QApplication::clipboard()->setText(
        "transferflags " + ui.lneTransferFlags->text() + " loanflags " + ui.lneLoanFlags->text() + " otherflags " + ui.lneOtherFlags->text()
    ); });

    ui.chk1->setChecked(true);
    ui.chk2->setChecked(true);
    ui.chk3->setChecked(false);
    ui.cmb_1->setCurrentIndex(15);
    ui.cmb_2->setCurrentIndex(15);
    ui.cmb_3->setCurrentIndex(15);
    ui.cmb_4->setCurrentIndex(15);
    ui.cmb_5->setCurrentIndex(15);
    ui.cmb_6->setCurrentIndex(15);
    ui.cmb_7->setCurrentIndex(15);
    ui.cmb_8->setCurrentIndex(15);
    ui.cmb_9->setCurrentIndex(15);
    ui.cmb_10->setCurrentIndex(15);
    ui.cmb_11->setCurrentIndex(15);
    ui.cmb_12->setCurrentIndex(15);
    ui.cmb_13->setCurrentIndex(0);
    ui.cmb_14->setCurrentIndex(0);
    ui.cmb_15->setCurrentIndex(0);
}

UInt ComboBoxCurrentIndex(QComboBox *comboBox) {
    auto index = comboBox->currentIndex();
    if (index < 0)
        return 0;
    return index;
}

void FlagCalculatorDialog::Recalc() {
    UChar transferFlags = 0;
    Utils::SetFlag(transferFlags, 0x1, ui.chk1->isChecked());
    Utils::SetFlag(transferFlags, 0x2, ui.chk2->isChecked());
    Utils::SetFlag(transferFlags, 0x4, ui.chk3->isChecked());
    ui.lneTransferFlags->setText(QString::number(transferFlags));
    UInt loanFlags =
        (Utils::Clamp(ComboBoxCurrentIndex(ui.cmb_1), 0, 0xF)) |
        (Utils::Clamp(ComboBoxCurrentIndex(ui.cmb_2), 0, 0xF) << 4) |
        (Utils::Clamp(ComboBoxCurrentIndex(ui.cmb_3), 0, 0xF) << 8) |
        (Utils::Clamp(ComboBoxCurrentIndex(ui.cmb_4), 0, 0xF) << 12) |
        (Utils::Clamp(ComboBoxCurrentIndex(ui.cmb_5), 0, 0xF) << 16) |
        (Utils::Clamp(ComboBoxCurrentIndex(ui.cmb_6), 0, 0xF) << 20) |
        (Utils::Clamp(ComboBoxCurrentIndex(ui.cmb_7), 0, 0xF) << 24) |
        (Utils::Clamp(ComboBoxCurrentIndex(ui.cmb_8), 0, 0xF) << 28);
    ui.lneLoanFlags->setText(QString::number(loanFlags));
    UInt otherFlags =
        (Utils::Clamp(ComboBoxCurrentIndex(ui.cmb_9), 0, 0xF)) |
        (Utils::Clamp(ComboBoxCurrentIndex(ui.cmb_10), 0, 0xF) << 4) |
        (Utils::Clamp(ComboBoxCurrentIndex(ui.cmb_11), 0, 0xF) << 8) |
        (Utils::Clamp(ComboBoxCurrentIndex(ui.cmb_12), 0, 0xF) << 12) |
        (Utils::Clamp(ComboBoxCurrentIndex(ui.cmb_13), 0, 0x1F) << 16) |
        (Utils::Clamp(ComboBoxCurrentIndex(ui.cmb_14), 0, 0x1F) << 21) |
        (Utils::Clamp(ComboBoxCurrentIndex(ui.cmb_15), 0, 0x1F) << 26);
    ui.lneOtherFlags->setText(QString::number(otherFlags));
}
