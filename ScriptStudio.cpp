#include "ScriptStudio.h"
#include "Compiler.h"
#include <QtWidgets>
#include "FifamReadWrite.h"
#include "FlagCalculatorDialog.h"
#include "OptionsDialog.h"
#include "Version.h"

wchar_t const *Version = SCRIPTSTUDIO_VERSION;

ScriptStudio::ScriptStudio(Settings const &settings, QWidget *parent) : QMainWindow(parent) {
    uiSettings = settings;
    ui.setupUi(this);
    ui.splitter->setCollapsible(0, false);
    UpdatePathLabel();
    ui.twCompList->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui.twCompList->setHorizontalHeaderLabels(QStringList() << "Type" << "ID (Hex)" << "ID (Script)" << "Reference" << "Direct Reference" << "Name" << "Teams");
    teInput = new TextEdit;
    ui.layoutLeft->addWidget(teInput);
    teInput->setEditorFont(QFont(uiSettings.fontFamily, uiSettings.fontSize));
    teInput->setLineNumbersVisible(uiSettings.showLineNumbers);

    completer = new QCompleter(this);
    completer->setModel(getCompleterModel());
    completer->setModelSorting(QCompleter::CaseInsensitivelySortedModel);
    completer->setCaseSensitivity(Qt::CaseInsensitive);
    completer->setWrapAround(false);

    teInput->setCompleter(completer);
    teInput->setAcceptRichText(false);
    teInput->setLineWrapMode(QTextEdit::LineWrapMode::NoWrap);

    highlighter = new Highlighter(uiSettings.darkTheme, teInput->document());
    teInput->installEventFilter(this);

    gameComboBox = new QComboBox();
    gameComboBox->setSizeAdjustPolicy(QComboBox::AdjustToContents);
    for (UInt i = 7; i <= 14; i++)
        gameComboBox->addItem(QString("FIFAM %1").arg(i, 2, 10, QChar('0')));
    if (uiSettings.game == "FIFAM 07")
        gameComboBox->setCurrentIndex(0);
    else if (uiSettings.game == "FIFAM 08")
        gameComboBox->setCurrentIndex(1);
    else if (uiSettings.game == "FIFAM 09")
        gameComboBox->setCurrentIndex(2);
    else if (uiSettings.game == "FIFAM 10")
        gameComboBox->setCurrentIndex(3);
    else if (uiSettings.game == "FIFAM 11")
        gameComboBox->setCurrentIndex(4);
    else if (uiSettings.game == "FIFAM 12")
        gameComboBox->setCurrentIndex(5);
    else if (uiSettings.game == "FIFAM 13")
        gameComboBox->setCurrentIndex(6);
    else if (uiSettings.game == "FIFAM 14")
        gameComboBox->setCurrentIndex(7);
    else
        gameComboBox->setCurrentIndex(6);
    ui.toolBar->insertWidget(ui.actionUCP, gameComboBox);
    QWidget *spacer = new QWidget();
    spacer->setFixedSize(4, 4);
    ui.toolBar->insertWidget(ui.actionUCP, spacer);
    instructionsComboBox = new QComboBox();
    instructionsComboBox->setSizeAdjustPolicy(QComboBox::AdjustToContents);
    instructionsComboBox->addItem("Default");
    instructionsComboBox->addItem("Universal");
    if (uiSettings.mode == 0 || uiSettings.mode == 1)
        instructionsComboBox->setCurrentIndex(uiSettings.mode);
    else
        instructionsComboBox->setCurrentIndex(0);
    ui.toolBar->insertWidget(ui.actionUCP, instructionsComboBox);
    ui.toolBar->insertSeparator(ui.actionUCP);

    teInput->setFocus();
    setWindowIcon(QIcon(":/ScriptStudio/ss_icon.png"));
    setWindowTitle("ScriptStudio " + QString::fromStdWString(Version));

    timerSyntaxHighlight.setSingleShot(true);
    timerSyntaxHighlight.start(1000);

    timerAutoCompile.setSingleShot(true);

    connect(&timerSyntaxHighlight, &QTimer::timeout, [=] {
        teInput->blockSignals(true);
        highlighter->rehighlight();
        teInput->blockSignals(false);
    });

    connect(&timerAutoCompile, &QTimer::timeout, [=] {
        Recompile();
    });

    connect(teInput, &QTextEdit::textChanged, [=] {
        auto savedScrollbarPos = ui.teOutput->verticalScrollBar()->value();
        if (uiSettings.autoCompile) {
            if (uiSettings.autoCompileDelay == 0)
                Recompile();
            else
                timerAutoCompile.start(uiSettings.autoCompileDelay);
        }
        if (!teInput->toPlainText().isEmpty() && !openingNewFile)
            unsavedChanges = true;
        timerSyntaxHighlight.start(1000);
        ui.teOutput->verticalScrollBar()->setValue(savedScrollbarPos);
    });

    connect(gameComboBox, (void (QComboBox::*)(int))&QComboBox::currentIndexChanged, [=](int) {
        uiSettings.game = gameComboBox->currentText();
        Recompile();
    });

    connect(instructionsComboBox, (void (QComboBox::*)(int))&QComboBox::currentIndexChanged, [=](int) {
        uiSettings.mode = instructionsComboBox->currentIndex();
        Recompile();
    });

    ui.chkBonuses->setChecked(uiSettings.checkBonuses);
    ui.chkMatchdays->setChecked(uiSettings.checkMatchdays);
    ui.chkNames->setChecked(uiSettings.checkNames);
    ui.chkTeams->setChecked(uiSettings.checkTeams);

    connect(ui.chkBonuses, &QCheckBox::clicked, [=](bool) {
        uiSettings.checkBonuses = ui.chkBonuses->isChecked();
        Recompile();
    });

    connect(ui.chkMatchdays, &QCheckBox::clicked, [=](bool) {
        uiSettings.checkMatchdays = ui.chkMatchdays->isChecked();
        Recompile();
    });

    connect(ui.chkNames, &QCheckBox::clicked, [=](bool) {
        uiSettings.checkNames = ui.chkNames->isChecked();
        Recompile();
    });

    connect(ui.chkTeams, &QCheckBox::clicked, [=](bool) {
        uiSettings.checkTeams = ui.chkTeams->isChecked();
        Recompile();
    });

    connect(ui.toolBar, &QToolBar::orientationChanged, [=] {
        if (ui.toolBar->orientation() == Qt::Vertical) {
            for (UInt i = 7; i <= 14; i++)
                gameComboBox->setItemText(i - 7, QString("%1").arg(i, 2, 10, QChar('0')));
            instructionsComboBox->setItemText(0, "Def");
            instructionsComboBox->setItemText(1, "Uni");
        }
        else {
            for (UInt i = 7; i <= 14; i++)
                gameComboBox->setItemText(i - 7, QString("FIFAM %1").arg(i, 2, 10, QChar('0')));
            instructionsComboBox->setItemText(0, "Default");
            instructionsComboBox->setItemText(1, "Universal");
        }
        uiSettings.toolBarOrientation = ui.toolBar->orientation();
    });

    if (uiSettings.toolBarOrientation == Qt::Vertical) {
        ui.toolBar->setOrientation(Qt::Vertical);
        addToolBar(Qt::LeftToolBarArea, ui.toolBar);
    }

    connect(ui.actionExit, &QAction::triggered, [=] {
        close();
    });

    connect(ui.actionAbout, &QAction::triggered, [=] {
        QMessageBox::about(this, "About ScriptStudio", "ScriptStudio " + QString::fromWCharArray(Version) + "\nmade by Dmitri\nUniversal Converter Project");
    });

    connect(ui.actionDocumentation, &QAction::triggered, [=] {
        QDesktopServices::openUrl(QUrl("https://fifam.miraheze.org/wiki/Universal_Converter_Project_Scripting_Syntax"));
    });

    connect(ui.actionUndo, &QAction::triggered, [=] {
        teInput->undo();
    });

    connect(ui.actionRedo, &QAction::triggered, [&] {
        teInput->redo();
    });

    connect(ui.actionSelect_All, &QAction::triggered, [=] {
        teInput->selectAll();
    });

    connect(ui.actionOptions, &QAction::triggered, [=] {
        OptionsDialog dialog(uiSettings, this);
        if (dialog.exec() == QDialog::Accepted) {
            dialog.applyTo(uiSettings);
            teInput->setEditorFont(QFont(uiSettings.fontFamily, uiSettings.fontSize));
            teInput->setLineNumbersVisible(uiSettings.showLineNumbers);
        }
    });

    connect(ui.actionCompileTo, &QAction::triggered, [=] {
        QString fixtureText = ui.teOutputFixture->toPlainText();
        static char const *compileText1 = "Compile Script";
        static char const *compileText2 = "Compile Script (file 1 of 2)";
        static char const *compileExt1 = "Text Files (*.txt);;Sav Files (*.sav);;All Files (*)";
        static char const *compileExt2 = "Sav Files (*.sav);;Text Files (*.txt);;All Files (*)";
        QString fileName = QFileDialog::getSaveFileName(this,
            tr(fixtureText.isEmpty() ? compileText1 : compileText2), uiSettings.compilePath,
            tr(fixtureText.isEmpty() ? compileExt1 : compileExt2));
        if (fileName.isEmpty())
            return;
        else {
            uiSettings.compilePath = fileName;
            if (!currentFilePath.isEmpty()) {
                QFile file(currentFilePath);
                if (file.open(QIODevice::Text | QIODevice::WriteOnly)) {
                    QTextStream out(&file);
                    out.setGenerateByteOrderMark(true);
                    out << teInput->toPlainText();
                    file.close();
                    unsavedChanges = false;
                }
            }
            {
                QFile file(fileName);
                if (!file.open(QIODevice::Text | QIODevice::WriteOnly)) {
                    QMessageBox::warning(this, tr("Unable to open file"), file.errorString());
                    return;
                }
                QString text = ui.teErrors->toPlainText();
                if (text.isEmpty())
                    text = ui.teOutput->toPlainText();
                QTextStream out(&file);
                out.setGenerateByteOrderMark(true);
                out << text;
                file.close();
                if (!fixtureText.isEmpty()) {
                    fileName = QFileDialog::getSaveFileName(this,
                        tr("Compile Fixture (file 2 of 2)"), QFileInfo(uiSettings.compilePath).absoluteDir().absolutePath(),
                        tr(compileExt2));
                    if (fileName.isEmpty())
                        return;
                    QFile fileFixture(fileName);
                    if (!fileFixture.open(QIODevice::Text | QIODevice::WriteOnly)) {
                        QMessageBox::warning(this, tr("Unable to open file"), fileFixture.errorString());
                        return;
                    }
                    QString text = ui.teErrors->toPlainText();
                    if (text.isEmpty())
                        text = ui.teOutputFixture->toPlainText();
                    QTextStream outFixture(&fileFixture);
                    outFixture.setGenerateByteOrderMark(true);
                    outFixture << text;
                    fileFixture.close();
                }
            }
        }
    });

    connect(ui.actionDecompile_from, &QAction::triggered, [=] {
        if (unsavedChanges) {
            if (QMessageBox::question(this, "Confirm decompile",
                "Current script is not saved. Are you sure you want to decompile another script? You will lose all unsaved changes.", QMessageBox::Yes | QMessageBox::No) ==
                QMessageBox::No)
            {
                return;
            }
        }
        QString fileName = QFileDialog::getOpenFileName(this,
            tr("Decompile Script"), uiSettings.compilePath,
            tr("Text Files (*.txt);;Sav Files (*.sav);;All Files (*)"));
        if (fileName.isEmpty())
            return;
        openingNewFile = true;
        teInput->clear();
        ui.teOutput->clear();
        ui.teOutputData->clear();
        ui.teOutputFixture->clear();
        ui.teErrors->clear();
        ui.twCompList->setRowCount(0);
        currentFilePath.clear();
        UpdatePathLabel();
        unsavedChanges = false;
        String decompiledText;
        Int selectedGame = gameComboBox->currentIndex();
        if (selectedGame < 0 || selectedGame > 7)
            selectedGame = 14;
        else
            selectedGame += 7;
        Bool universalMode = instructionsComboBox->currentIndex() == 1;
        teInput->clear();
        if (!ScriptEngine::Decompile(fileName.toStdWString(), decompiledText, selectedGame, universalMode)) {
            QMessageBox::warning(this, tr("Unable to decompile script"), "Unable to decompile \"" + fileName + "\"");
            openingNewFile = false;
            return;
        }
        teInput->setPlainText(QString::fromStdWString(decompiledText));
        openingNewFile = false;
    });

    connect(ui.actionSave_As, &QAction::triggered, [=] {
        QString fileName = QFileDialog::getSaveFileName(this,
            tr("Save Script"), uiSettings.filePath,
            tr("UCP Script Files (*.ucpsc);;All Files (*)"));
        if (fileName.isEmpty())
            return;
        else {
            currentFilePath = fileName;
            UpdatePathLabel();
            AddRecentFile(currentFilePath);
            QDir dir = QFileInfo(currentFilePath).absoluteDir();
            uiSettings.filePath = dir.absolutePath();
            QString text = ui.teErrors->toPlainText();
            if (text.isEmpty())
                text = ui.teOutput->toPlainText();
            QFile file(currentFilePath);
            if (!file.open(QIODevice::Text | QIODevice::WriteOnly)) {
                QMessageBox::warning(this, tr("Unable to open file"), file.errorString());
                return;
            }
            QTextStream out(&file);
            out.setGenerateByteOrderMark(true);
            out << teInput->toPlainText();
            file.close();
            unsavedChanges = false;
        }
    });

    connect(ui.actionSave, &QAction::triggered, [=] {
        if (currentFilePath.isEmpty()) {
            QString fileName = QFileDialog::getSaveFileName(this,
                tr("Save Script"), uiSettings.filePath,
                tr("UCP Script Files (*.ucpsc);;All Files (*)"));
            if (fileName.isEmpty())
                return;
            else {
                currentFilePath = fileName;
                UpdatePathLabel();
                AddRecentFile(currentFilePath);
                QDir dir = QFileInfo(currentFilePath).absoluteDir();
                uiSettings.filePath = dir.absolutePath();
                QString text = ui.teErrors->toPlainText();
                if (text.isEmpty())
                    text = ui.teOutput->toPlainText();
                QFile file(currentFilePath);
                if (!file.open(QIODevice::Text | QIODevice::WriteOnly)) {
                    QMessageBox::warning(this, tr("Unable to open file"), file.errorString());
                    return;
                }
                QTextStream out(&file);
                out.setGenerateByteOrderMark(true);
                out << teInput->toPlainText();
                file.close();
                unsavedChanges = false;
            }
        }
        else {
            QFile file(currentFilePath);
            if (!file.open(QIODevice::Text | QIODevice::WriteOnly)) {
                QMessageBox::warning(this, tr("Unable to open file"), file.errorString());
                return;
            }
            QTextStream out(&file);
            out.setGenerateByteOrderMark(true);
            out << teInput->toPlainText();
            file.close();
            unsavedChanges = false;
        }
    });

    connect(ui.actionOpen, &QAction::triggered, [=] {
        if (unsavedChanges) {
            if (QMessageBox::question(this, "Confirm open",
                "Current script is not saved. Are you sure you want to open another script? You will lose all unsaved changes.", QMessageBox::Yes | QMessageBox::No) ==
                QMessageBox::No)
            {
                return;
            }
        }
        QString filename = QFileDialog::getOpenFileName(this, tr("Open File"), uiSettings.filePath,
            tr("UCP Script Files (*.ucpsc);;All Files (*)"));
        if (filename.isEmpty())
            return;
        OpenFile(filename);
    });

    recentFilesMenu = new QMenu("Open recent", this);
    ui.menuFile->insertMenu(ui.actionSave, recentFilesMenu);
    recentFilesMenu->setEnabled(!uiSettings.recentFiles.isEmpty());

    connect(recentFilesMenu, &QMenu::aboutToShow, [=] {
        recentFilesMenu->clear();
        int number = 1;
        for (QString const &path : uiSettings.recentFiles) {
            QString text = QDir::toNativeSeparators(path);
            text.replace("&", "&&");
            QString const label = number == 10 ? QString("1&0 ") : QString("&%1 ").arg(number);
            connect(recentFilesMenu->addAction(label + text), &QAction::triggered, [=] {
                if (unsavedChanges) {
                    if (QMessageBox::question(this, "Confirm open",
                        "Current script is not saved. Are you sure you want to open another script? You will lose all unsaved changes.", QMessageBox::Yes | QMessageBox::No) ==
                        QMessageBox::No)
                    {
                        return;
                    }
                }
                if (!QFileInfo::exists(path)) {
                    QMessageBox::warning(this, tr("Unable to open file"), "\"" + QDir::toNativeSeparators(path) + "\" no longer exists.");
                    RemoveRecentFile(path);
                    return;
                }
                OpenFile(path);
            });
            number++;
        }
    });

    connect(ui.actionFlag_Calculator, &QAction::triggered, [=] {
        if (!flagCalculator)
            flagCalculator = new FlagCalculatorDialog(this);  // create new window
        flagCalculator->show();
        flagCalculator->activateWindow();
    });

    if (uiSettings.ucpMode)
        ui.actionUCP->trigger();

    connect(ui.actionUCP, &QAction::triggered, [=] {
        uiSettings.ucpMode = !uiSettings.ucpMode;
        Recompile();
    });

    if (uiSettings.darkTheme)
        ui.actionDark->setChecked(true);
    else
        ui.actionLight->setChecked(true);

    connect(ui.actionLight, &QAction::triggered, [=] {
        ThemeChanged(false);
    });

    connect(ui.actionDark, &QAction::triggered, [=] {
        ThemeChanged(true);
    });

    connect(ui.btnCompile, &QPushButton::clicked, [=] {
        Recompile();
    });

    connect(ui.chkAutoCompile, &QCheckBox::stateChanged, [=](int) {
        uiSettings.autoCompile = ui.chkAutoCompile->isChecked();
        ui.lblAutoCompileDelay->setEnabled(ui.chkAutoCompile->isChecked());
        ui.sbAutoCompileDelay->setEnabled(ui.chkAutoCompile->isChecked());
        ui.btnCompile->setEnabled(!ui.chkAutoCompile->isChecked());
        Recompile();
    });

    ui.chkAutoCompile->setChecked(uiSettings.autoCompile);

    if (uiSettings.autoCompileDelay >= 0 && uiSettings.autoCompileDelay <= 99999)
        ui.sbAutoCompileDelay->setValue(uiSettings.autoCompileDelay);

    connect(ui.sbAutoCompileDelay, QOverload<int>::of(&QSpinBox::valueChanged), [=](int) {
        uiSettings.autoCompileDelay = ui.sbAutoCompileDelay->value();
    });
}

ScriptStudio::~ScriptStudio() {
    QSettings settings(QApplication::applicationDirPath().append("/settings.ini"), QSettings::IniFormat);
    settings.setValue("MAIN/THEME", uiSettings.darkTheme ? "dark" : "light");
    settings.setValue("MAIN/TOOLBAR_ORIENTATION", uiSettings.toolBarOrientation);
    settings.setValue("MAIN/GAME", uiSettings.game);
    settings.setValue("MAIN/MODE", uiSettings.mode);
    settings.setValue("MAIN/UCP", uiSettings.ucpMode);
    settings.setValue("MAIN/AUTOCOMPILE", uiSettings.autoCompile);
    settings.setValue("MAIN/AUTOCOMPILE_DELAY", uiSettings.autoCompileDelay);
    settings.setValue("MAIN/CHECK_TEAMS", uiSettings.checkTeams);
    settings.setValue("MAIN/CHECK_NAMES", uiSettings.checkNames);
    settings.setValue("MAIN/CHECK_MATCHDAYS", uiSettings.checkMatchdays);
    settings.setValue("MAIN/CHECK_BONUSES", uiSettings.checkBonuses);
    settings.setValue("MAIN/FILE_PATH", uiSettings.filePath);
    settings.setValue("MAIN/COMPILE_PATH", uiSettings.compilePath);
    settings.setValue("MAIN/FONT_FAMILY", uiSettings.fontFamily);
    settings.setValue("MAIN/FONT_SIZE", uiSettings.fontSize);
    settings.setValue("MAIN/SHOW_LINE_NUMBERS", uiSettings.showLineNumbers);
    settings.setValue("MAIN/RECENT_FILES", uiSettings.recentFiles);
    delete flagCalculator;
}

QAbstractItemModel *ScriptStudio::getCompleterModel() {
    QStringList words = {
        "competition", "comp", "pool", "league", "round", "cup", "group", "super_cup", "league_cup",
        "buildCounter", "reserveAssessmentTeams", "buildUEFA5", "getChamp", "getEuropeanAssessmentTeams", "getUEFA5Tab", "fillAssessmentReserves", "getUEFA5SureTab", "getChampOrRunnerUp", "getUEFA5SureUIC", "getTabXToY", "getTabSureXToYZ", "getTabLevelXToY", "getTabSpare", "getTabLevelStartXToY", "getEuropeanAssessmentCupwinner", "getUEFA5ChampOrFinalist", "getWinner", "getLoser", "getPool", "getNatUEFA5WithHost", "getNatUEFA5WithoutHost", "getNatSouthAmerica", "getNatAmerica", "getNatAfrica", "getNatAsia", "getNatOceania", "getHost", "getInternationalTabLevelXToY", "getInternationalSpare", "getRunnerUp", "getTabLevelIndoor", "getRelegatedTeams", "getInternationalTeams", "getCCFaWinner", "getCCSpare", "getChampCountryTeam", "getRandomNationalTeam", "changeTeamTypes", "getFairnessTeam", "copyLeagueData", "getNationalTeam", "getNationalTeamWithoutHost", "shuffleTeams", "get", "getBottom", "getAll", "getBottomAll", "getFromTo", "getBottomFromTo",
        "index", "relegation", "teams", "flags", "matchdays", "matchdays2", "names", "fixtures", "type", "sorting", "bonus", "bonuses", "subs", "level", "allow_res", "constraints", "league_level", "rel", "rel_indoor", "rel_reserve", "take_points", "rounds", "attendance", "att", "transfers", "trn", "eu_age_limit", "eu_max_signs", "template", "two_legs", "second_leg", "replay", "extra_time", "penalties", "penalty", "silver_goal", "golden_goal", "without_away_goal", "no_flags", "drawing", "format", "transferflags", "loanflags", "otherflags", "use_eoe", "use_end_of_entry",
        "Europe", "SouthAmerica", "NorthAmerica", "Africa", "Asia", "Oceania", "International", "None", "ChampionsLeague", "UefaCup", "Toyota", "EuroSuperCup", "WorldClubChamp", "UIC", "QualiWC", "QualiEC", "WorldCup", "EuroCup", "U20WorldCup", "ConfedCup", "CopaAmerica",  "ICC", "EuroNLQ", "EuroNL", "YouthChampionsLeague", "Continental1", "Continental2", "NamCup", "NamNL", "NamNLQ", "NamCupQ", "AsiaCup", "AsiaCupQ", "OfcCup", "AfricaCup", "AfricaCupQ", "U20WCQ", "U17WC", "U17WCQ", "U21EC", "U21ECQ", "U19EC", "U19ECQ", "U17EC", "U17ECQ", "Olympic", "OlympicQ", "ConferenceLeague", "Finalissima", "Custom1", "Custom2", "Custom3", "Custom4", "Custom5", "Custom6", "Custom7", "Custom8", "Custom9", "Custom10", "Indoor", "NatUEFA5", "MapNorthSouth", "MapWestEast", "MapLeague", "Nationality", "BestTabPos", "CountryStrength", "UEFA5Shuffle", "Random", "Last16", "ChampionsCupLast16", "NorthSouth", "ChampionsCupGroup", "PrevPointsDiff", "Continent", "DrawWorldCup", "DrawEuroCup", "GoalDiff", "Goals", "DirectMatches", "Quali", "Quali2", "Quali3", "PreRound1", "Round1", "Round2", "Round3", "Round4", "Round5", "Group1", "Group2", "Last16", "Quarterfinal", "Semifinal", "Final", "Final3rdPlace", "FA_Germany", "FA_England", "FA_France", "FA_Spain", "FA_Italy", "LeagueCup_Germany", "LeagueCup_England", "LeagueCup_France", "CC_FA_Germany_32_1", "CC_FA_Germany_32_2", "FA_Scotland", "LeagueCup_Scotland", "LeaguecupDiv2And3", "ConferenceCup", "Supercup1Leg", "Supercup2Leg", "FriendlyMatch", "Tournament4Teams", "RelegationSwitherland", "RelegationEngland3", "FA_Cup_Small", "CC_FA_Germany_128", "CC_FA_Germany_64", "CC_FA_Germany_32_3", "CC_FA_Germany_64_32",
        "Albania", "Andorra", "Armenia", "Austria", "Azerbaijan", "Belarus", "Belgium", "BosniaHerzegovina", "Bulgaria", "Croatia", "Cyprus", "CzechRepublic", "Denmark", "England", "Estonia", "FaroeIslands", "Finland", "France", "Macedonia", "Georgia", "Germany", "Greece", "Hungary", "Iceland", "Ireland", "Israel", "Italy", "Latvia", "Liechtenstein", "Lithuania", "Luxembourg", "Malta", "Moldova", "Netherlands", "NorthernIreland", "Norway", "Poland", "Portugal", "Romania", "Russia", "SanMarino", "Scotland", "Slovakia", "Slovenia", "Spain", "Sweden", "Switzerland", "Turkey", "Ukraine", "Wales", "Serbia", "Argentina", "Bolivia", "Brazil", "Chile", "Colombia", "Ecuador", "Paraguay", "Peru", "Uruguay", "Venezuela", "Anguilla", "AntiguaAndBarbuda", "Aruba", "Bahamas", "Barbados", "Belize", "Bermuda", "BritishVirginIs", "Canada", "CaymanIslands", "CostaRica", "Cuba", "Dominica", "DominicanRepublic", "ElSalvador", "Grenada", "Guatemala", "Guyana", "Haiti", "Honduras", "Jamaica", "Mexico", "Montserrat", "NetherlandsAntil", "Nicaragua", "Panama", "PuertoRico", "StKittsNevis", "StLucia", "StVincentGren", "Surinam", "TrinidadTobago", "TurksAndCaicos", "UnitedStates", "USVirginIslands", "Algeria", "Angola", "Benin", "Botswana", "BurkinaFaso", "Burundi", "Cameroon", "CapeVerdeIslands", "CentralAfricanRep", "Chad", "Congo", "CoteDIvoire", "Djibouti", "DRCongo", "Egypt", "EquatorialGuinea", "Eritrea", "Ethiopia", "Gabon", "Gambia", "Ghana", "Guinea", "GuineaBissau", "Kenya", "Lesotho", "Liberia", "Libya", "Madagascar", "Malawi", "Mali", "Mauritania", "Mauritius", "Morocco", "Mozambique", "Namibia", "Niger", "Nigeria", "Rwanda", "SaoTomeEPrincipe", "Senegal", "Seychelles", "SierraLeone", "Somalia", "SouthAfrica", "Sudan", "Swaziland", "Tanzania", "Togo", "Tunisia", "Uganda", "Zambia", "Zimbabwe", "Afghanistan", "Bahrain", "Bangladesh", "Bhutan", "BruneiDarussalam", "Cambodia", "China", "Taiwan", "Guam", "HongKong", "India", "Indonesia", "Iran", "Iraq", "Japan", "Jordan", "Kazakhstan", "KoreaDPR", "KoreaRepublic", "Kuwait", "Kyrgyzstan", "Laos", "Lebanon", "Macao", "Malaysia", "Maldives", "Mongolia", "Myanmar", "Nepal", "Oman", "Pakistan", "PalestinianAuthority", "Philippines", "Qatar", "SaudiArabia", "Singapore", "SriLanka", "Syria", "Tajikistan", "Thailand", "Turkmenistan", "UnitedArabEmirates", "Uzbekistan", "Vietnam", "Yemen", "AmericanSamoa", "Australia", "CookIslands", "Fiji", "NewZealand", "PapuaNewGuinea", "Samoa", "SolomonIslands", "Tahiti", "Tonga", "Vanuatu", "Gibraltar", "Montenegro", "Greenland", "Kosovo", "NorthMacedonia", "Eswatini", "Curacao", "NewCaledonia", "Comoros", "Bonaire", "FrenchGuiana", "Guadeloupe", "Martinique", "SaintMartin", "SintMaarten", "Reunion", "SouthSudan", "Zanzibar", "NorthernMarianaIslands", "TimorLeste", "Kiribati", "Tuvalu", "Micronesia",
        "First", "Reserve", "YouthA", "YouthB",
        "ID_PREQUALI1", "ID_PREQUALI2", "ID_PREQUALI3", "ID_QUALI", "ID_ROUND1", "ID_ROUND2", "ID_ROUND3", "ID_ROUND4", "ID_ROUND5", "ID_LAST_16", "ID_QUARTERFINAL", "ID_SEMIFINAL", "ID_FINAL", "ID_GROUP_A", "ID_GROUP_B", "ID_GROUP_C", "ID_GROUP_D", "ID_GROUP_E", "ID_GROUP_F", "ID_GROUP_G", "ID_GROUP_H", "ID_GROUP_I", "ID_GROUP_J", "ID_GROUP_K", "ID_GROUP_L", "ID_RELEGATION", "ID_GROUP_1", "ID_GROUP_2", "ID_GROUP_3", "ID_GROUP_4", "ID_RESERVE_1", "ID_RESERVE_2", "ID_SOUTHAMERICA", "ID_3RD_PLACE", "ID_PLAY_OFF", "ID_OBERLIGA", "ID_VERBANDSLIGA", "ID_LANDESLIGA", "ID_BEZIRKSLIGA", "ID_KREISLIGAA", "ID_KREISLIGAB", "ID_RESERVE_A", "ID_RESERVE_B", "ID_RESERVE_C", "ID_PLAYOFF", "ID_FINAL_3RD_PLACE",
    };
    words.sort(Qt::CaseInsensitive);
    return new QStringListModel(words, completer);
}

void ScriptStudio::Recompile() {
    QString text = teInput->toPlainText();
    String out, outFixture, outData;
    Int selectedGame = gameComboBox->currentIndex();
    if (selectedGame < 0 || selectedGame > 7)
        selectedGame = 14;
    else
        selectedGame += 7;
    Bool universalMode = instructionsComboBox->currentIndex() == 1;
    Vector<String> definitions;
    compilerOptions.checkBonuses = ui.chkBonuses->isChecked();
    compilerOptions.checkMatchdays = ui.chkMatchdays->isChecked();
    compilerOptions.checkNames = ui.chkNames->isChecked();
    compilerOptions.checkTeams = ui.chkTeams->isChecked();
    Vector<CompDesc> compsInfo;
    ui.twCompList->setRowCount(0);
    if (ScriptEngine::Compile(text.toStdWString(), out, outFixture, outData, compsInfo, selectedGame, universalMode, uiSettings.ucpMode, Version, compilerOptions, definitions)) {
        highlighter->additionalHighlightRules.clear();
        for (auto const &d : definitions)
            highlighter->additionalHighlightRules.append(QRegularExpression("\\b" + QString::fromStdWString(d) + "\\b"));
        ui.teOutput->setPlainText(QString::fromStdWString(out));
        ui.teOutputFixture->setPlainText(QString::fromStdWString(outFixture));
        ui.teOutputData->setPlainText(QString::fromStdWString(outData));
        ui.teErrors->clear();
        if (!compsInfo.empty()) {
            ui.twCompList->setRowCount(compsInfo.size());
            UInt rowIndex = 0;
            for (auto const &ci : compsInfo) {
                ui.twCompList->setItem(rowIndex, 0, new QTableWidgetItem(QString::fromStdWString(ci.type.ToStr())));
                ui.twCompList->setItem(rowIndex, 1, new QTableWidgetItem(QString::fromStdWString(ci.id.ToHexStr())));
                ui.twCompList->setItem(rowIndex, 2, new QTableWidgetItem(QString::fromStdWString(ci.id.ToStr())));
                ui.twCompList->setItem(rowIndex, 3, new QTableWidgetItem(QString::fromStdWString(ci.refName)));
                ui.twCompList->setItem(rowIndex, 4, new QTableWidgetItem(QString::fromStdWString(ci.dirRefName)));
                ui.twCompList->setItem(rowIndex, 5, new QTableWidgetItem(QString::fromStdWString(ci.name)));
                ui.twCompList->setItem(rowIndex, 6, new QTableWidgetItem(QString::number(ci.teams)));
                rowIndex++;
            }
        }
    }
    else
        ui.teErrors->setPlainText(QString::fromStdWString(out));
}

void ScriptStudio::closeEvent(QCloseEvent *event) {
    event->ignore();
    if (!unsavedChanges || QMessageBox::question(this,
        "Confirm exit", "Current script is not saved. Are you sure you want to exit?", QMessageBox::Yes | QMessageBox::No) ==
        QMessageBox::Yes)
    {
        event->accept();
    }
}

void ScriptStudio::ReadCompsData(QString const &dataPath) {
    if (!QDir(dataPath).exists())
        return;
    QDirIterator it(dataPath, QStringList() << "*.txt", QDir::Files);
    while (it.hasNext()) {
        QString filePath = it.next();
        QString fileName = QFileInfo(filePath).fileName();
        UInt compId = Utils::SafeConvertInt<UInt>(fileName.toStdWString(), true);
        if (compId > 0) {
            FifamReader reader(filePath.toStdWString(), 14);
            if (reader.Available()) {
                while (!reader.IsEof()) {
                    if (!reader.EmptyLine()) {
                        auto savedPos = reader.GetPosition();
                        String blockName;
                        reader.ReadLine(blockName);
                        reader.SetPosition(savedPos);
                        if (blockName == L"name") {
                            auto ary = reader.ReadLineArray<String>();
                            if (ary.size() == 2)
                                compilerOptions.compOptions[compId].name = ary[1];
                        }
                        else if (blockName == L"teams") {
                            auto ary = reader.ReadLineArray<String>();
                            if (ary.size() > 1) {
                                for (UInt i = 1; i < ary.size(); i++)
                                    compilerOptions.compOptions[compId].teams.push_back(Utils::SafeConvertInt<UInt>(ary[i], true));
                            }
                        }
                        else if (blockName == L"attendance") {
                            auto ary = reader.ReadLineArray<UInt>();
                            if (ary.size() == 2)
                                compilerOptions.compOptions[compId].attendanceMultiplier = ary[1];
                        }
                        else if (blockName == L"transfers") {
                            auto ary = reader.ReadLineArray<UInt>();
                            if (ary.size() == 2)
                                compilerOptions.compOptions[compId].transfersMultiplier = ary[1];
                        }
                    }
                    else
                        reader.SkipLine();
                }
            }
        }
    }
}

void ScriptStudio::OpenFile(QString const &filename) {
    openingNewFile = true;
    teInput->clear();
    ui.teOutput->clear();
    ui.teOutputData->clear();
    ui.teOutputFixture->clear();
    ui.teErrors->clear();
    ui.twCompList->setRowCount(0);
    currentFilePath.clear();
    UpdatePathLabel();
    unsavedChanges = false;
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, tr("Unable to open file"), file.errorString());
        openingNewFile = false;
        return;
    }
    QTextStream in(&file);
    teInput->setPlainText(in.readAll());
    file.close();
    currentFilePath = filename;
    UpdatePathLabel();
    AddRecentFile(currentFilePath);
    QDir dir = QFileInfo(currentFilePath).absoluteDir();
    uiSettings.filePath = dir.absolutePath();
    if (!uiSettings.compilePath.isEmpty()) {
        QDir dir = QFileInfo(uiSettings.compilePath).absoluteDir();
        uiSettings.compilePath = dir.absolutePath();
    }
    openingNewFile = false;
}

void ScriptStudio::RemoveRecentFile(QString const &filename) {
    QString const target = QFileInfo(filename).absoluteFilePath();
    for (int i = uiSettings.recentFiles.size() - 1; i >= 0; i--) {
        if (QFileInfo(uiSettings.recentFiles[i]).absoluteFilePath().compare(target, Qt::CaseInsensitive) == 0)
            uiSettings.recentFiles.removeAt(i);
    }
    recentFilesMenu->setEnabled(!uiSettings.recentFiles.isEmpty());
}

void ScriptStudio::AddRecentFile(QString const &filename) {
    static int const MaxRecentFiles = 10;
    RemoveRecentFile(filename);
    uiSettings.recentFiles.prepend(filename);
    while (uiSettings.recentFiles.size() > MaxRecentFiles)
        uiSettings.recentFiles.removeLast();
    recentFilesMenu->setEnabled(true);
}

void ScriptStudio::UpdatePathLabel() {
    ui.lblPath->setText(currentFilePath);
    ui.lblPath->setVisible(!currentFilePath.isEmpty());
}

void ScriptStudio::ThemeChanged(bool dark) {
    ui.actionDark->setChecked(dark);
    ui.actionLight->setChecked(!dark);
    if (uiSettings.darkTheme != dark) {
        if (!themeMessageShown) {
            QMessageBox msgBox(this);
            msgBox.setText("The theme will be changed on next application start.");
            msgBox.exec();
            themeMessageShown = true;
        }
        uiSettings.darkTheme = dark;
    }
}
