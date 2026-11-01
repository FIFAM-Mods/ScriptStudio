#pragma once
#include <QtWidgets/QMainWindow>
#include "ui_ScriptStudio.h"
#include "Highlighter.h"
#include "ScriptTextEdit.h"
#include "Compiler.h"
#include "FlagCalculatorDialog.h"
#include "Settings.h"

class ScriptStudio : public QMainWindow
{
    Q_OBJECT

public:
    Highlighter *highlighter;
    Settings uiSettings;

    ScriptStudio(Settings const &settings, QWidget *parent = Q_NULLPTR);
    ~ScriptStudio();
    void closeEvent(QCloseEvent *event);
    void Recompile();
    QAbstractItemModel *getCompleterModel();
    void ReadCompsData(QString const &dataPath);
    void ThemeChanged(bool dark);
    FlagCalculatorDialog *flagCalculator = nullptr;

private:
    Ui::ScriptStudioClass ui;
    bool unsavedChanges = false;
    bool openingNewFile = false;
    bool themeMessageShown = false;
    QString currentFilePath;
    QComboBox *gameComboBox;
    QComboBox *instructionsComboBox;
    QCompleter *completer;
    TextEdit *teInput;

    CompilerOptions compilerOptions;
    QTimer timerSyntaxHighlight;
    QTimer timerAutoCompile;
};
