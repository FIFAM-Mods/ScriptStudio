/********************************************************************************
** Form generated from reading UI file 'ScriptStudio.ui'
**
** Created by: Qt User Interface Compiler version 5.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SCRIPTSTUDIO_H
#define UI_SCRIPTSTUDIO_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ScriptStudioClass
{
public:
    QAction *actionCompileTo;
    QAction *actionDecompile_from;
    QAction *actionDocumentation;
    QAction *actionAbout;
    QAction *actionExit;
    QAction *actionOpen;
    QAction *actionSave;
    QAction *actionSave_As;
    QAction *actionUndo;
    QAction *actionRedo;
    QAction *actionCalendar_Helper;
    QAction *actionFlag_Calculator;
    QAction *actionSelect_All;
    QAction *actionUCP;
    QAction *actionLight;
    QAction *actionDark;
    QWidget *centralWidget;
    QGridLayout *gridLayout;
    QSplitter *splitter;
    QWidget *layoutWidget1;
    QVBoxLayout *layoutLeft;
    QLabel *lblPath;
    QWidget *layoutWidget2;
    QVBoxLayout *layoutRight;
    QHBoxLayout *layoutRightCompile;
    QCheckBox *chkAutoCompile;
    QHBoxLayout *layoutAutoCompileDelay;
    QLabel *lblAutoCompileDelay;
    QSpinBox *sbAutoCompileDelay;
    QPushButton *btnCompile;
    QHBoxLayout *layoutRightHeader;
    QLabel *lblOutput;
    QGridLayout *layoutOptions;
    QCheckBox *chkNames;
    QCheckBox *chkTeams;
    QCheckBox *chkMatchdays;
    QCheckBox *chkBonuses;
    QTextEdit *teErrors;
    QTabWidget *tabWidget;
    QWidget *tab1;
    QGridLayout *gridLayout_2;
    QTextEdit *teOutput;
    QWidget *tab2;
    QGridLayout *gridLayout_3;
    QTextEdit *teOutputFixture;
    QWidget *tab3;
    QGridLayout *gridLayout_4;
    QTextEdit *teOutputData;
    QWidget *tabCompList;
    QGridLayout *gridLayout_5;
    QTableWidget *twCompList;
    QMenuBar *menuBar;
    QMenu *menuFile;
    QMenu *menuHelp;
    QMenu *menuEdit;
    QMenu *menuTheme;
    QToolBar *toolBar;

    void setupUi(QMainWindow *ScriptStudioClass)
    {
        if (ScriptStudioClass->objectName().isEmpty())
            ScriptStudioClass->setObjectName(QStringLiteral("ScriptStudioClass"));
        ScriptStudioClass->resize(1000, 700);
        ScriptStudioClass->setMinimumSize(QSize(400, 300));
        actionCompileTo = new QAction(ScriptStudioClass);
        actionCompileTo->setObjectName(QStringLiteral("actionCompileTo"));
        QIcon icon;
        icon.addFile(QStringLiteral(":/ScriptStudio/Resources/compile.png"), QSize(), QIcon::Normal, QIcon::Off);
        actionCompileTo->setIcon(icon);
        actionDecompile_from = new QAction(ScriptStudioClass);
        actionDecompile_from->setObjectName(QStringLiteral("actionDecompile_from"));
        actionDecompile_from->setEnabled(false);
        actionDocumentation = new QAction(ScriptStudioClass);
        actionDocumentation->setObjectName(QStringLiteral("actionDocumentation"));
        actionAbout = new QAction(ScriptStudioClass);
        actionAbout->setObjectName(QStringLiteral("actionAbout"));
        actionExit = new QAction(ScriptStudioClass);
        actionExit->setObjectName(QStringLiteral("actionExit"));
        actionOpen = new QAction(ScriptStudioClass);
        actionOpen->setObjectName(QStringLiteral("actionOpen"));
        QIcon icon1;
        icon1.addFile(QStringLiteral(":/ScriptStudio/Resources/open.png"), QSize(), QIcon::Normal, QIcon::On);
        actionOpen->setIcon(icon1);
        actionSave = new QAction(ScriptStudioClass);
        actionSave->setObjectName(QStringLiteral("actionSave"));
        QIcon icon2;
        icon2.addFile(QStringLiteral(":/ScriptStudio/Resources/save.png"), QSize(), QIcon::Normal, QIcon::On);
        actionSave->setIcon(icon2);
        actionSave_As = new QAction(ScriptStudioClass);
        actionSave_As->setObjectName(QStringLiteral("actionSave_As"));
        actionUndo = new QAction(ScriptStudioClass);
        actionUndo->setObjectName(QStringLiteral("actionUndo"));
        QIcon icon3;
        icon3.addFile(QStringLiteral(":/ScriptStudio/Resources/undo.png"), QSize(), QIcon::Normal, QIcon::Off);
        actionUndo->setIcon(icon3);
        actionRedo = new QAction(ScriptStudioClass);
        actionRedo->setObjectName(QStringLiteral("actionRedo"));
        QIcon icon4;
        icon4.addFile(QStringLiteral(":/ScriptStudio/Resources/redo.png"), QSize(), QIcon::Normal, QIcon::Off);
        actionRedo->setIcon(icon4);
        actionCalendar_Helper = new QAction(ScriptStudioClass);
        actionCalendar_Helper->setObjectName(QStringLiteral("actionCalendar_Helper"));
        QIcon icon5;
        icon5.addFile(QStringLiteral(":/ScriptStudio/Resources/calendar.png"), QSize(), QIcon::Normal, QIcon::Off);
        actionCalendar_Helper->setIcon(icon5);
        actionFlag_Calculator = new QAction(ScriptStudioClass);
        actionFlag_Calculator->setObjectName(QStringLiteral("actionFlag_Calculator"));
        QIcon icon6;
        icon6.addFile(QStringLiteral(":/ScriptStudio/Resources/flag.png"), QSize(), QIcon::Normal, QIcon::Off);
        actionFlag_Calculator->setIcon(icon6);
        actionSelect_All = new QAction(ScriptStudioClass);
        actionSelect_All->setObjectName(QStringLiteral("actionSelect_All"));
        QIcon icon7;
        icon7.addFile(QStringLiteral(":/ScriptStudio/Resources/selectall.png"), QSize(), QIcon::Normal, QIcon::Off);
        actionSelect_All->setIcon(icon7);
        actionUCP = new QAction(ScriptStudioClass);
        actionUCP->setObjectName(QStringLiteral("actionUCP"));
        actionUCP->setCheckable(true);
        QIcon icon8;
        icon8.addFile(QStringLiteral(":/ScriptStudio/Resources/ucp.png"), QSize(), QIcon::Normal, QIcon::Off);
        actionUCP->setIcon(icon8);
        actionLight = new QAction(ScriptStudioClass);
        actionLight->setObjectName(QStringLiteral("actionLight"));
        actionLight->setCheckable(true);
        actionDark = new QAction(ScriptStudioClass);
        actionDark->setObjectName(QStringLiteral("actionDark"));
        actionDark->setCheckable(true);
        centralWidget = new QWidget(ScriptStudioClass);
        centralWidget->setObjectName(QStringLiteral("centralWidget"));
        gridLayout = new QGridLayout(centralWidget);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QStringLiteral("gridLayout"));
        splitter = new QSplitter(centralWidget);
        splitter->setObjectName(QStringLiteral("splitter"));
        splitter->setOrientation(Qt::Horizontal);
        layoutWidget1 = new QWidget(splitter);
        layoutWidget1->setObjectName(QStringLiteral("layoutWidget1"));
        layoutLeft = new QVBoxLayout(layoutWidget1);
        layoutLeft->setSpacing(6);
        layoutLeft->setContentsMargins(11, 11, 11, 11);
        layoutLeft->setObjectName(QStringLiteral("layoutLeft"));
        layoutLeft->setContentsMargins(0, 0, 0, 0);
        lblPath = new QLabel(layoutWidget1);
        lblPath->setObjectName(QStringLiteral("lblPath"));
        lblPath->setWordWrap(true);

        layoutLeft->addWidget(lblPath);

        splitter->addWidget(layoutWidget1);
        layoutWidget2 = new QWidget(splitter);
        layoutWidget2->setObjectName(QStringLiteral("layoutWidget2"));
        layoutRight = new QVBoxLayout(layoutWidget2);
        layoutRight->setSpacing(6);
        layoutRight->setContentsMargins(11, 11, 11, 11);
        layoutRight->setObjectName(QStringLiteral("layoutRight"));
        layoutRight->setContentsMargins(0, 0, 0, 0);
        layoutRightCompile = new QHBoxLayout();
        layoutRightCompile->setSpacing(6);
        layoutRightCompile->setObjectName(QStringLiteral("layoutRightCompile"));
        chkAutoCompile = new QCheckBox(layoutWidget2);
        chkAutoCompile->setObjectName(QStringLiteral("chkAutoCompile"));
        chkAutoCompile->setMaximumSize(QSize(110, 16777215));
        chkAutoCompile->setChecked(true);

        layoutRightCompile->addWidget(chkAutoCompile);

        layoutAutoCompileDelay = new QHBoxLayout();
        layoutAutoCompileDelay->setSpacing(6);
        layoutAutoCompileDelay->setObjectName(QStringLiteral("layoutAutoCompileDelay"));
        lblAutoCompileDelay = new QLabel(layoutWidget2);
        lblAutoCompileDelay->setObjectName(QStringLiteral("lblAutoCompileDelay"));
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(lblAutoCompileDelay->sizePolicy().hasHeightForWidth());
        lblAutoCompileDelay->setSizePolicy(sizePolicy);
        lblAutoCompileDelay->setMinimumSize(QSize(0, 0));
        lblAutoCompileDelay->setMaximumSize(QSize(70, 16777215));
        lblAutoCompileDelay->setBaseSize(QSize(30, 0));

        layoutAutoCompileDelay->addWidget(lblAutoCompileDelay);

        sbAutoCompileDelay = new QSpinBox(layoutWidget2);
        sbAutoCompileDelay->setObjectName(QStringLiteral("sbAutoCompileDelay"));
        sbAutoCompileDelay->setMaximumSize(QSize(60, 16777215));
        sbAutoCompileDelay->setMaximum(99999);

        layoutAutoCompileDelay->addWidget(sbAutoCompileDelay);


        layoutRightCompile->addLayout(layoutAutoCompileDelay);

        btnCompile = new QPushButton(layoutWidget2);
        btnCompile->setObjectName(QStringLiteral("btnCompile"));
        btnCompile->setEnabled(false);

        layoutRightCompile->addWidget(btnCompile);


        layoutRight->addLayout(layoutRightCompile);

        layoutRightHeader = new QHBoxLayout();
        layoutRightHeader->setSpacing(4);
        layoutRightHeader->setObjectName(QStringLiteral("layoutRightHeader"));
        lblOutput = new QLabel(layoutWidget2);
        lblOutput->setObjectName(QStringLiteral("lblOutput"));
        lblOutput->setAlignment(Qt::AlignBottom|Qt::AlignLeading|Qt::AlignLeft);

        layoutRightHeader->addWidget(lblOutput);

        layoutOptions = new QGridLayout();
        layoutOptions->setSpacing(2);
        layoutOptions->setObjectName(QStringLiteral("layoutOptions"));
        chkNames = new QCheckBox(layoutWidget2);
        chkNames->setObjectName(QStringLiteral("chkNames"));
        chkNames->setChecked(true);

        layoutOptions->addWidget(chkNames, 0, 1, 1, 1);

        chkTeams = new QCheckBox(layoutWidget2);
        chkTeams->setObjectName(QStringLiteral("chkTeams"));
        chkTeams->setChecked(true);

        layoutOptions->addWidget(chkTeams, 0, 0, 1, 1);

        chkMatchdays = new QCheckBox(layoutWidget2);
        chkMatchdays->setObjectName(QStringLiteral("chkMatchdays"));
        chkMatchdays->setChecked(true);

        layoutOptions->addWidget(chkMatchdays, 1, 0, 1, 1);

        chkBonuses = new QCheckBox(layoutWidget2);
        chkBonuses->setObjectName(QStringLiteral("chkBonuses"));

        layoutOptions->addWidget(chkBonuses, 1, 1, 1, 1);


        layoutRightHeader->addLayout(layoutOptions);


        layoutRight->addLayout(layoutRightHeader);

        teErrors = new QTextEdit(layoutWidget2);
        teErrors->setObjectName(QStringLiteral("teErrors"));
        teErrors->setMinimumSize(QSize(0, 50));
        teErrors->setMaximumSize(QSize(16777215, 50));
        teErrors->setUndoRedoEnabled(false);
        teErrors->setReadOnly(true);

        layoutRight->addWidget(teErrors);

        tabWidget = new QTabWidget(layoutWidget2);
        tabWidget->setObjectName(QStringLiteral("tabWidget"));
        tab1 = new QWidget();
        tab1->setObjectName(QStringLiteral("tab1"));
        gridLayout_2 = new QGridLayout(tab1);
        gridLayout_2->setSpacing(0);
        gridLayout_2->setContentsMargins(11, 11, 11, 11);
        gridLayout_2->setObjectName(QStringLiteral("gridLayout_2"));
        gridLayout_2->setContentsMargins(0, 0, 0, 0);
        teOutput = new QTextEdit(tab1);
        teOutput->setObjectName(QStringLiteral("teOutput"));
        QFont font;
        font.setFamily(QStringLiteral("Consolas"));
        teOutput->setFont(font);
        teOutput->setUndoRedoEnabled(false);
        teOutput->setReadOnly(true);

        gridLayout_2->addWidget(teOutput, 0, 0, 1, 1);

        tabWidget->addTab(tab1, QString());
        tab2 = new QWidget();
        tab2->setObjectName(QStringLiteral("tab2"));
        gridLayout_3 = new QGridLayout(tab2);
        gridLayout_3->setSpacing(0);
        gridLayout_3->setContentsMargins(11, 11, 11, 11);
        gridLayout_3->setObjectName(QStringLiteral("gridLayout_3"));
        gridLayout_3->setContentsMargins(0, 0, 0, 0);
        teOutputFixture = new QTextEdit(tab2);
        teOutputFixture->setObjectName(QStringLiteral("teOutputFixture"));
        teOutputFixture->setFont(font);
        teOutputFixture->setUndoRedoEnabled(false);
        teOutputFixture->setReadOnly(true);

        gridLayout_3->addWidget(teOutputFixture, 0, 0, 1, 1);

        tabWidget->addTab(tab2, QString());
        tab3 = new QWidget();
        tab3->setObjectName(QStringLiteral("tab3"));
        gridLayout_4 = new QGridLayout(tab3);
        gridLayout_4->setSpacing(0);
        gridLayout_4->setContentsMargins(11, 11, 11, 11);
        gridLayout_4->setObjectName(QStringLiteral("gridLayout_4"));
        gridLayout_4->setContentsMargins(0, 0, 0, 0);
        teOutputData = new QTextEdit(tab3);
        teOutputData->setObjectName(QStringLiteral("teOutputData"));
        teOutputData->setFont(font);
        teOutputData->setUndoRedoEnabled(false);
        teOutputData->setReadOnly(true);

        gridLayout_4->addWidget(teOutputData, 0, 0, 1, 1);

        tabWidget->addTab(tab3, QString());
        tabCompList = new QWidget();
        tabCompList->setObjectName(QStringLiteral("tabCompList"));
        gridLayout_5 = new QGridLayout(tabCompList);
        gridLayout_5->setSpacing(0);
        gridLayout_5->setContentsMargins(11, 11, 11, 11);
        gridLayout_5->setObjectName(QStringLiteral("gridLayout_5"));
        gridLayout_5->setContentsMargins(0, 0, 0, 0);
        twCompList = new QTableWidget(tabCompList);
        if (twCompList->columnCount() < 7)
            twCompList->setColumnCount(7);
        twCompList->setObjectName(QStringLiteral("twCompList"));
        twCompList->setVerticalScrollMode(QAbstractItemView::ScrollPerItem);
        twCompList->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
        twCompList->setSortingEnabled(true);
        twCompList->setRowCount(0);
        twCompList->setColumnCount(7);
        twCompList->horizontalHeader()->setDefaultSectionSize(40);
        twCompList->horizontalHeader()->setMinimumSectionSize(40);
        twCompList->horizontalHeader()->setStretchLastSection(true);
        twCompList->verticalHeader()->setDefaultSectionSize(23);

        gridLayout_5->addWidget(twCompList, 0, 0, 1, 1);

        tabWidget->addTab(tabCompList, QString());

        layoutRight->addWidget(tabWidget);

        splitter->addWidget(layoutWidget2);

        gridLayout->addWidget(splitter, 0, 0, 1, 1);

        ScriptStudioClass->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(ScriptStudioClass);
        menuBar->setObjectName(QStringLiteral("menuBar"));
        menuBar->setGeometry(QRect(0, 0, 1000, 21));
        menuFile = new QMenu(menuBar);
        menuFile->setObjectName(QStringLiteral("menuFile"));
        menuHelp = new QMenu(menuBar);
        menuHelp->setObjectName(QStringLiteral("menuHelp"));
        menuEdit = new QMenu(menuBar);
        menuEdit->setObjectName(QStringLiteral("menuEdit"));
        menuTheme = new QMenu(menuBar);
        menuTheme->setObjectName(QStringLiteral("menuTheme"));
        ScriptStudioClass->setMenuBar(menuBar);
        toolBar = new QToolBar(ScriptStudioClass);
        toolBar->setObjectName(QStringLiteral("toolBar"));
        toolBar->setEnabled(true);
        ScriptStudioClass->addToolBar(Qt::TopToolBarArea, toolBar);

        menuBar->addAction(menuFile->menuAction());
        menuBar->addAction(menuEdit->menuAction());
        menuBar->addAction(menuTheme->menuAction());
        menuBar->addAction(menuHelp->menuAction());
        menuFile->addSeparator();
        menuFile->addAction(actionOpen);
        menuFile->addAction(actionSave);
        menuFile->addAction(actionSave_As);
        menuFile->addAction(actionCompileTo);
        menuFile->addAction(actionDecompile_from);
        menuFile->addSeparator();
        menuFile->addAction(actionExit);
        menuHelp->addAction(actionDocumentation);
        menuHelp->addSeparator();
        menuHelp->addAction(actionAbout);
        menuEdit->addAction(actionUndo);
        menuEdit->addAction(actionRedo);
        menuEdit->addAction(actionSelect_All);
        menuTheme->addSeparator();
        menuTheme->addAction(actionLight);
        menuTheme->addAction(actionDark);
        toolBar->addAction(actionOpen);
        toolBar->addAction(actionSave);
        toolBar->addAction(actionCompileTo);
        toolBar->addSeparator();
        toolBar->addAction(actionUndo);
        toolBar->addAction(actionRedo);
        toolBar->addSeparator();
        toolBar->addAction(actionUCP);
        toolBar->addSeparator();
        toolBar->addAction(actionCalendar_Helper);
        toolBar->addAction(actionFlag_Calculator);

        retranslateUi(ScriptStudioClass);

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(ScriptStudioClass);
    } // setupUi

    void retranslateUi(QMainWindow *ScriptStudioClass)
    {
        ScriptStudioClass->setWindowTitle(QApplication::translate("ScriptStudioClass", "ScriptStudio", nullptr));
        actionCompileTo->setText(QApplication::translate("ScriptStudioClass", "Compile To...", nullptr));
#ifndef QT_NO_TOOLTIP
        actionCompileTo->setToolTip(QApplication::translate("ScriptStudioClass", "Compile To...", nullptr));
#endif // QT_NO_TOOLTIP
#ifndef QT_NO_SHORTCUT
        actionCompileTo->setShortcut(QApplication::translate("ScriptStudioClass", "Ctrl+Shift+C", nullptr));
#endif // QT_NO_SHORTCUT
        actionDecompile_from->setText(QApplication::translate("ScriptStudioClass", "Decompile From...", nullptr));
#ifndef QT_NO_TOOLTIP
        actionDecompile_from->setToolTip(QApplication::translate("ScriptStudioClass", "Decompile From...", nullptr));
#endif // QT_NO_TOOLTIP
        actionDocumentation->setText(QApplication::translate("ScriptStudioClass", "Documentation", nullptr));
#ifndef QT_NO_SHORTCUT
        actionDocumentation->setShortcut(QApplication::translate("ScriptStudioClass", "F1", nullptr));
#endif // QT_NO_SHORTCUT
        actionAbout->setText(QApplication::translate("ScriptStudioClass", "About", nullptr));
        actionExit->setText(QApplication::translate("ScriptStudioClass", "Exit", nullptr));
        actionOpen->setText(QApplication::translate("ScriptStudioClass", "Open", nullptr));
#ifndef QT_NO_SHORTCUT
        actionOpen->setShortcut(QApplication::translate("ScriptStudioClass", "Ctrl+Shift+O", nullptr));
#endif // QT_NO_SHORTCUT
        actionSave->setText(QApplication::translate("ScriptStudioClass", "Save", nullptr));
#ifndef QT_NO_SHORTCUT
        actionSave->setShortcut(QApplication::translate("ScriptStudioClass", "Ctrl+S", nullptr));
#endif // QT_NO_SHORTCUT
        actionSave_As->setText(QApplication::translate("ScriptStudioClass", "Save As...", nullptr));
#ifndef QT_NO_TOOLTIP
        actionSave_As->setToolTip(QApplication::translate("ScriptStudioClass", "Save As...", nullptr));
#endif // QT_NO_TOOLTIP
#ifndef QT_NO_SHORTCUT
        actionSave_As->setShortcut(QApplication::translate("ScriptStudioClass", "Ctrl+Shift+S", nullptr));
#endif // QT_NO_SHORTCUT
        actionUndo->setText(QApplication::translate("ScriptStudioClass", "Undo", nullptr));
#ifndef QT_NO_TOOLTIP
        actionUndo->setToolTip(QApplication::translate("ScriptStudioClass", "Undo", nullptr));
#endif // QT_NO_TOOLTIP
        actionRedo->setText(QApplication::translate("ScriptStudioClass", "Redo", nullptr));
#ifndef QT_NO_TOOLTIP
        actionRedo->setToolTip(QApplication::translate("ScriptStudioClass", "Redo", nullptr));
#endif // QT_NO_TOOLTIP
        actionCalendar_Helper->setText(QApplication::translate("ScriptStudioClass", "Calendar Helper", nullptr));
#ifndef QT_NO_TOOLTIP
        actionCalendar_Helper->setToolTip(QApplication::translate("ScriptStudioClass", "Calendar Helper (not implemented)", nullptr));
#endif // QT_NO_TOOLTIP
        actionFlag_Calculator->setText(QApplication::translate("ScriptStudioClass", "Flag Calculator", nullptr));
#ifndef QT_NO_TOOLTIP
        actionFlag_Calculator->setToolTip(QApplication::translate("ScriptStudioClass", "Flag Calculator", nullptr));
#endif // QT_NO_TOOLTIP
        actionSelect_All->setText(QApplication::translate("ScriptStudioClass", "Select All", nullptr));
#ifndef QT_NO_TOOLTIP
        actionSelect_All->setToolTip(QApplication::translate("ScriptStudioClass", "Select All", nullptr));
#endif // QT_NO_TOOLTIP
#ifndef QT_NO_SHORTCUT
        actionSelect_All->setShortcut(QApplication::translate("ScriptStudioClass", "Ctrl+A", nullptr));
#endif // QT_NO_SHORTCUT
        actionUCP->setText(QApplication::translate("ScriptStudioClass", "UCP", nullptr));
#ifndef QT_NO_TOOLTIP
        actionUCP->setToolTip(QApplication::translate("ScriptStudioClass", "UCP Patch Mode", nullptr));
#endif // QT_NO_TOOLTIP
        actionLight->setText(QApplication::translate("ScriptStudioClass", "Light", nullptr));
        actionDark->setText(QApplication::translate("ScriptStudioClass", "Dark", nullptr));
        lblPath->setText(QString());
        chkAutoCompile->setText(QApplication::translate("ScriptStudioClass", "Auto-compile", nullptr));
        lblAutoCompileDelay->setText(QApplication::translate("ScriptStudioClass", "Delay (ms)", nullptr));
        btnCompile->setText(QApplication::translate("ScriptStudioClass", "Compile", nullptr));
        lblOutput->setText(QApplication::translate("ScriptStudioClass", "Output:", nullptr));
        chkNames->setText(QApplication::translate("ScriptStudioClass", "Check names", nullptr));
        chkTeams->setText(QApplication::translate("ScriptStudioClass", "Check teams", nullptr));
        chkMatchdays->setText(QApplication::translate("ScriptStudioClass", "Check matchdays", nullptr));
        chkBonuses->setText(QApplication::translate("ScriptStudioClass", "Check bonuses", nullptr));
        teErrors->setHtml(QApplication::translate("ScriptStudioClass", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'MS Shell Dlg 2'; font-size:8.25pt; font-weight:400; font-style:normal;\">\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px; font-family:'Consolas';\"><br /></p></body></html>", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab1), QApplication::translate("ScriptStudioClass", "Script", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab2), QApplication::translate("ScriptStudioClass", "Fixture", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab3), QApplication::translate("ScriptStudioClass", "Data", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabCompList), QApplication::translate("ScriptStudioClass", "Competitions List", nullptr));
        menuFile->setTitle(QApplication::translate("ScriptStudioClass", "File", nullptr));
        menuHelp->setTitle(QApplication::translate("ScriptStudioClass", "Help", nullptr));
        menuEdit->setTitle(QApplication::translate("ScriptStudioClass", "Edit", nullptr));
        menuTheme->setTitle(QApplication::translate("ScriptStudioClass", "Theme", nullptr));
        toolBar->setWindowTitle(QApplication::translate("ScriptStudioClass", "toolBar", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ScriptStudioClass: public Ui_ScriptStudioClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SCRIPTSTUDIO_H
