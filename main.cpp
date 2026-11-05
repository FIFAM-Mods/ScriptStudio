#include "ScriptStudio.h"
#include <QtWidgets/QApplication>
#include <QSplashScreen>
#include "DarkStyle.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QSettings settings(QApplication::applicationDirPath().append("/settings.ini"), QSettings::IniFormat);
    Settings uiSettings;
    uiSettings.darkTheme = settings.value("MAIN/THEME", "light").toString() == "dark";
    uiSettings.toolBarOrientation = settings.value("MAIN/TOOLBAR_ORIENTATION", Qt::Orientation::Horizontal).toInt();
    uiSettings.game = settings.value("MAIN/GAME", "FIFAM 13").toString();
    uiSettings.mode = settings.value("MAIN/MODE", 0).toInt();
    uiSettings.ucpMode = settings.value("MAIN/UCP", true).toBool();
    uiSettings.autoCompile = settings.value("MAIN/AUTOCOMPILE", true).toBool();
    uiSettings.autoCompileDelay = settings.value("MAIN/AUTOCOMPILE_DELAY", 100).toInt();
    uiSettings.checkTeams = settings.value("MAIN/CHECK_TEAMS", true).toBool();
    uiSettings.checkNames = settings.value("MAIN/CHECK_NAMES", true).toBool();
    uiSettings.checkMatchdays = settings.value("MAIN/CHECK_MATCHDAYS", true).toBool();
    uiSettings.checkBonuses = settings.value("MAIN/CHECK_BONUSES", false).toBool();
    uiSettings.filePath = settings.value("MAIN/FILE_PATH").toString();
    uiSettings.compilePath = settings.value("MAIN/COMPILE_PATH").toString();
    uiSettings.fontFamily = settings.value("MAIN/FONT_FAMILY", uiSettings.fontFamily).toString();
    uiSettings.fontSize = settings.value("MAIN/FONT_SIZE", uiSettings.fontSize).toInt();
    uiSettings.showLineNumbers = settings.value("MAIN/SHOW_LINE_NUMBERS", uiSettings.showLineNumbers).toBool();
    uiSettings.recentFiles = settings.value("MAIN/RECENT_FILES").toStringList();
    if (uiSettings.darkTheme)
        a.setStyle(new DarkStyle);
    QPixmap pixmap(":/ScriptStudio/ss_logo.png");
    QSplashScreen splash(pixmap);
    splash.show();
    a.processEvents();
    ScriptStudio w(uiSettings);
    w.ReadCompsData(a.applicationDirPath() + "/data");
    w.show();
    splash.finish(&w);
    return a.exec();
}
