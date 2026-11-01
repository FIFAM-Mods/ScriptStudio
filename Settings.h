#pragma once
#include <QString>

struct Settings {
    bool darkTheme = false;
    int toolBarOrientation = Qt::Orientation::Horizontal;
    QString filePath;
    QString compilePath;
    QString game;
    int mode = 0;
    bool ucpMode = true;
    bool autoCompile = true;
    int autoCompileDelay = 100;
    bool checkTeams = true;
    bool checkNames = true;
    bool checkMatchdays = true;
    bool checkBonuses = false;
};
