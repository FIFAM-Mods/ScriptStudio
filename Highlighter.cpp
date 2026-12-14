#include "Highlighter.h"

Highlighter::Highlighter(bool darkTheme, QTextDocument *parent)
    : QSyntaxHighlighter(parent)
{
    HighlightingRule rule;

    compTypesFormat.setForeground(darkTheme ? QColor(78, 201, 176) : QColor(0, 128, 192));
    compTypesFormat.setFontWeight(QFont::Bold);
    QStringList compTypesPatterns;
    compTypesPatterns << "\\bcomp\\b" << "\\bcompetition\\b" << "\\bpool\\b" << "\\bround\\b" << "\\bleague\\b" << "\\bgroup\\b" << "\\bcup\\b" << "\\bcountry_level\\b"
        << "\\bleague_cup\\b" << "\\bsuper_cup\\b" << "\\bgroups\\b" << "\\bpots\\b" << "\\brounds_grid\\b";
    foreach(const QString &pattern, compTypesPatterns) {
        rule.pattern = QRegularExpression(pattern);
        rule.format = compTypesFormat;
        highlightingRules.append(rule);
    }

    compRelTypesFormat.setForeground(darkTheme ? QColor(214, 157, 133) : QColor(255, 0, 0));
    compRelTypesFormat.setFontWeight(QFont::Bold);
    QStringList compRelTypesPatterns;
    compRelTypesPatterns << "\\brelegation\\b";
    foreach(const QString &pattern, compRelTypesPatterns) {
        rule.pattern = QRegularExpression(pattern);
        rule.format = compRelTypesFormat;
        highlightingRules.append(rule);
    }

    compOptionsFormat.setForeground(darkTheme ? QColor(127, 127, 127) : QColor(128, 128, 192));
    compOptionsFormat.setFontWeight(QFont::Bold);
    QStringList compOptionsPatterns;
    compOptionsPatterns << "\\bteams\\b" << "\\bflags\\b" << "\\bmatchdays\\b" << "\\bmatchdays2\\b" << "\\bnames\\b" << "\\bfixtures\\b" << "\\btype\\b" << "\\bindex\\b"
        << "\\bsorting\\b" << "\\bbonus\\b" << "\\bbonuses\\b" << "\\bsubs\\b" << "\\blevel\\b" << "\\ballow_res\\b" << "\\bconstraints\\b"
        << "\\bleague_level\\b" << "\\brel\\b" << "\\brel_indoor\\b" << "\\brel_reserve\\b" << "\\btake_points\\b" << "\\brounds\\b" << "\\battendance\\b"
        << "\\batt\\b" << "\\btransfers\\b" << "\\btrn\\b" << "\\beu_age_limit\\b" << "\\beu_max_signs\\b" << "\\btemplate\\b"
        << "\\btwo_legs\\b" << "\\bsecond_leg\\b" << "\\breplay\\b" << "\\bextra_time\\b" << "\\bpenalties\\b" << "\\bpenalty\\b" << "\\bsilver_goal\\b" << "\\bgolden_goal\\b" << "\\bwithout_away_goal\\b" << "\\bno_flags\\b"
        << "\\bdrawing\\b" << "\\bformat\\b" << "\\btransferflags\\b" << "\\bloanflags\\b" << "\\botherflags\\b" << "\\buse_eoe\\b" << "\\buse_end_of_entry\\b";
    foreach(const QString &pattern, compOptionsPatterns) {
        rule.pattern = QRegularExpression(pattern);
        rule.format = compOptionsFormat;
        highlightingRules.append(rule);
    }

    enumFormat.setForeground(darkTheme ? QColor(184, 215, 163) : QColor(128, 128, 64));
    enumFormat.setFontWeight(QFont::Bold);
    QStringList enumPatterns;
    enumPatterns << "(?i)\\bEurope\\b" << "(?i)\\bSouthAmerica\\b" << "(?i)\\bNorthAmerica\\b" << "(?i)\\bAfrica\\b" << "(?i)\\bAsia\\b" << "(?i)\\bOceania\\b" << "(?i)\\bInternational\\b"
        << "(?i)\\bNone\\b"
        << "(?i)\\bFirst\\b" << "(?i)\\bReserve\\b" << "(?i)\\bYouthA\\b" << "(?i)\\bYouthB\\b"
        << "(?i)\\bChampionsLeague\\b" << "(?i)\\bUefaCup\\b" << "(?i)\\bConferenceLeague\\b" << "(?i)\\bFinalissima\\b" << "(?i)\\bToyota\\b" << "(?i)\\bEuroSuperCup\\b" << "(?i)\\bWorldClubChamp\\b" << "(?i)\\bUIC\\b" << "(?i)\\bQualiWC\\b" << "(?i)\\bQualiEC\\b" << "(?i)\\bWorldCup\\b" << "(?i)\\bEuroCup\\b" << "(?i)\\bU20WorldCup\\b" << "(?i)\\bConfedCup\\b" << "(?i)\\bCopaAmerica\\b" << "(?i)\\bICC\\b" << "(?i)\\bEuroNLQ\\b" << "(?i)\\bEuroNL\\b" << "(?i)\\bYouthChampionsLeague\\b" << "(?i)\\bContinental1\\b" << "(?i)\\bContinental2\\b" << "(?i)\\bNamCup\\b" << "(?i)\\bNamNL\\b" << "(?i)\\bNamNLQ\\b" << "(?i)\\bNamCupQ\\b" << "(?i)\\bAsiaCup\\b" << "(?i)\\bAsiaCupQ\\b" << "(?i)\\bOfcCup\\b" << "(?i)\\bAfricaCup\\b" << "(?i)\\bAfricaCupQ\\b" << "(?i)\\bU20WCQ\\b" << "(?i)\\bU17WC\\b" << "(?i)\\bU17WCQ\\b" << "(?i)\\bU21EC\\b" << "(?i)\\bU21ECQ\\b" << "(?i)\\bU19EC\\b" << "(?i)\\bU19ECQ\\b" << "(?i)\\bU17EC\\b" << "(?i)\\bU17ECQ\\b" << "(?i)\\bOlympic\\b" << "(?i)\\bOlympicQ\\b" << "(?i)\\bCustom1\\b" << "(?i)\\bCustom2\\b" << "(?i)\\bCustom3\\b" << "(?i)\\bCustom4\\b" << "(?i)\\bCustom5\\b" << "(?i)\\bCustom6\\b" << "(?i)\\bCustom7\\b" << "(?i)\\bCustom8\\b" << "(?i)\\bCustom9\\b" << "(?i)\\bCustom10\\b"
        << "(?i)\\bIndoor\\b" << "(?i)\\bNatUEFA5\\b" << "(?i)\\bMapNorthSouth\\b" << "(?i)\\bMapWestEast\\b" << "(?i)\\bMapLeague\\b" << "(?i)\\bNationality\\b" << "(?i)\\bBestTabPos\\b" << "(?i)\\bCountryStrength\\b" << "(?i)\\bUEFA5Shuffle\\b" << "(?i)\\bRandom\\b" << "(?i)\\bLast16\\b" << "(?i)\\bChampionsCupLast16\\b" << "(?i)\\bNorthSouth\\b" << "(?i)\\bChampionsCupGroup\\b" << "(?i)\\bPrevPointsDiff\\b" << "(?i)\\bContinent\\b" << "(?i)\\bDrawWorldCup\\b" << "(?i)\\bDrawEuroCup\\b" << "(?i)\\bCopaAmerica\\b"
        << "(?i)\\bGoalDiff\\b" << "(?i)\\bGD\\b" << "(?i)\\bGoals\\b" << "(?i)\\bG\\b" << "(?i)\\bDirectMatches\\b" << "(?i)\\bDM\\b"
        << "(?i)\\bQuali\\b" << "(?i)\\bQuali2\\b" << "(?i)\\bQuali3\\b" << "(?i)\\bPreRound1\\b" << "(?i)\\bRound1\\b" << "(?i)\\bRound2\\b" << "(?i)\\bRound3\\b" << "(?i)\\bRound4\\b" << "(?i)\\bRound5\\b" << "(?i)\\bGroup1\\b" << "(?i)\\bGroup2\\b" << "(?i)\\bLast16\\b" << "(?i)\\bQuarterfinal\\b" << "(?i)\\bSemifinal\\b" << "(?i)\\bFinal\\b" << "(?i)\\bFinal3rdPlace\\b"
        << "(?i)\\bFA_Germany\\b" << "(?i)\\bFA_England\\b" << "(?i)\\bFA_France\\b" << "(?i)\\bFA_Spain\\b" << "(?i)\\bFA_Italy\\b" << "(?i)\\bLeagueCup_Germany\\b" << "(?i)\\bLeagueCup_England\\b" << "(?i)\\bLeagueCup_France\\b" << "(?i)\\bCC_FA_Germany_32_1\\b" << "(?i)\\bCC_FA_Germany_32_2\\b" << "(?i)\\bFA_Scotland\\b" << "(?i)\\bLeagueCup_Scotland\\b" << "(?i)\\bLeaguecupDiv2And3\\b" << "(?i)\\bConferenceCup\\b" << "(?i)\\bSupercup1Leg\\b" << "(?i)\\bSupercup2Leg\\b" << "(?i)\\bFriendlyMatch\\b" << "(?i)\\bTournament4Teams\\b" << "(?i)\\bRelegationSwitherland\\b" << "(?i)\\bRelegationEngland3\\b" << "(?i)\\bFA_Cup_Small\\b" << "(?i)\\bCC_FA_Germany_128\\b" << "(?i)\\bCC_FA_Germany_64\\b" << "(?i)\\bCC_FA_Germany_32_3\\b" << "(?i)\\bCC_FA_Germany_64_32\\b"
        << "(?i)\\bAlbania\\b" << "(?i)\\bAndorra\\b" << "(?i)\\bArmenia\\b" << "(?i)\\bAustria\\b" << "(?i)\\bAzerbaijan\\b" << "(?i)\\bBelarus\\b" << "(?i)\\bBelgium\\b" << "(?i)\\bBosniaHerzegovina\\b" << "(?i)\\bBulgaria\\b" << "(?i)\\bCroatia\\b" << "(?i)\\bCyprus\\b" << "(?i)\\bCzechRepublic\\b" << "(?i)\\bDenmark\\b" << "(?i)\\bEngland\\b" << "(?i)\\bEstonia\\b" << "(?i)\\bFaroeIslands\\b" << "(?i)\\bFinland\\b" << "(?i)\\bFrance\\b" << "(?i)\\bMacedonia\\b" << "(?i)\\bGeorgia\\b" << "(?i)\\bGermany\\b" << "(?i)\\bGreece\\b" << "(?i)\\bHungary\\b" << "(?i)\\bIceland\\b" << "(?i)\\bIreland\\b" << "(?i)\\bIsrael\\b" << "(?i)\\bItaly\\b" << "(?i)\\bLatvia\\b" << "(?i)\\bLiechtenstein\\b" << "(?i)\\bLithuania\\b" << "(?i)\\bLuxembourg\\b" << "(?i)\\bMalta\\b" << "(?i)\\bMoldova\\b" << "(?i)\\bNetherlands\\b" << "(?i)\\bNorthernIreland\\b" << "(?i)\\bNorway\\b" << "(?i)\\bPoland\\b" << "(?i)\\bPortugal\\b" << "(?i)\\bRomania\\b" << "(?i)\\bRussia\\b" << "(?i)\\bSanMarino\\b" << "(?i)\\bScotland\\b" << "(?i)\\bSlovakia\\b" << "(?i)\\bSlovenia\\b" << "(?i)\\bSpain\\b" << "(?i)\\bSweden\\b" << "(?i)\\bSwitzerland\\b" << "(?i)\\bTurkey\\b" << "(?i)\\bUkraine\\b" << "(?i)\\bWales\\b" << "(?i)\\bSerbia\\b" << "(?i)\\bArgentina\\b" << "(?i)\\bBolivia\\b" << "(?i)\\bBrazil\\b" << "(?i)\\bChile\\b" << "(?i)\\bColombia\\b" << "(?i)\\bEcuador\\b" << "(?i)\\bParaguay\\b" << "(?i)\\bPeru\\b" << "(?i)\\bUruguay\\b" << "(?i)\\bVenezuela\\b" << "(?i)\\bAnguilla\\b" << "(?i)\\bAntiguaAndBarbuda\\b" << "(?i)\\bAruba\\b" << "(?i)\\bBahamas\\b" << "(?i)\\bBarbados\\b" << "(?i)\\bBelize\\b" << "(?i)\\bBermuda\\b" << "(?i)\\bBritishVirginIs\\b" << "(?i)\\bCanada\\b" << "(?i)\\bCaymanIslands\\b" << "(?i)\\bCostaRica\\b" << "(?i)\\bCuba\\b" << "(?i)\\bDominica\\b" << "(?i)\\bDominicanRepublic\\b" << "(?i)\\bElSalvador\\b" << "(?i)\\bGrenada\\b" << "(?i)\\bGuatemala\\b" << "(?i)\\bGuyana\\b" << "(?i)\\bHaiti\\b" << "(?i)\\bHonduras\\b" << "(?i)\\bJamaica\\b" << "(?i)\\bMexico\\b" << "(?i)\\bMontserrat\\b" << "(?i)\\bNetherlandsAntil\\b" << "(?i)\\bNicaragua\\b" << "(?i)\\bPanama\\b" << "(?i)\\bPuertoRico\\b" << "(?i)\\bStKittsNevis\\b" << "(?i)\\bStLucia\\b" << "(?i)\\bStVincentGren\\b" << "(?i)\\bSurinam\\b" << "(?i)\\bTrinidadTobago\\b" << "(?i)\\bTurksAndCaicos\\b" << "(?i)\\bUnitedStates\\b" << "(?i)\\bUSVirginIslands\\b" << "(?i)\\bAlgeria\\b" << "(?i)\\bAngola\\b" << "(?i)\\bBenin\\b" << "(?i)\\bBotswana\\b" << "(?i)\\bBurkinaFaso\\b" << "(?i)\\bBurundi\\b" << "(?i)\\bCameroon\\b" << "(?i)\\bCapeVerdeIslands\\b" << "(?i)\\bCentralAfricanRep\\b" << "(?i)\\bChad\\b" << "(?i)\\bCongo\\b" << "(?i)\\bCoteDIvoire\\b" << "(?i)\\bDjibouti\\b" << "(?i)\\bDRCongo\\b" << "(?i)\\bEgypt\\b" << "(?i)\\bEquatorialGuinea\\b" << "(?i)\\bEritrea\\b" << "(?i)\\bEthiopia\\b" << "(?i)\\bGabon\\b" << "(?i)\\bGambia\\b" << "(?i)\\bGhana\\b" << "(?i)\\bGuinea\\b" << "(?i)\\bGuineaBissau\\b" << "(?i)\\bKenya\\b" << "(?i)\\bLesotho\\b" << "(?i)\\bLiberia\\b" << "(?i)\\bLibya\\b" << "(?i)\\bMadagascar\\b" << "(?i)\\bMalawi\\b" << "(?i)\\bMali\\b" << "(?i)\\bMauritania\\b" << "(?i)\\bMauritius\\b" << "(?i)\\bMorocco\\b" << "(?i)\\bMozambique\\b" << "(?i)\\bNamibia\\b" << "(?i)\\bNiger\\b" << "(?i)\\bNigeria\\b" << "(?i)\\bRwanda\\b" << "(?i)\\bSaoTomeEPrincipe\\b" << "(?i)\\bSenegal\\b" << "(?i)\\bSeychelles\\b" << "(?i)\\bSierraLeone\\b" << "(?i)\\bSomalia\\b" << "(?i)\\bSouthAfrica\\b" << "(?i)\\bSudan\\b" << "(?i)\\bSwaziland\\b" << "(?i)\\bTanzania\\b" << "(?i)\\bTogo\\b" << "(?i)\\bTunisia\\b" << "(?i)\\bUganda\\b" << "(?i)\\bZambia\\b" << "(?i)\\bZimbabwe\\b" << "(?i)\\bAfghanistan\\b" << "(?i)\\bBahrain\\b" << "(?i)\\bBangladesh\\b" << "(?i)\\bBhutan\\b" << "(?i)\\bBruneiDarussalam\\b" << "(?i)\\bCambodia\\b" << "(?i)\\bChina\\b" << "(?i)\\bTaiwan\\b" << "(?i)\\bGuam\\b" << "(?i)\\bHongKong\\b" << "(?i)\\bIndia\\b" << "(?i)\\bIndonesia\\b" << "(?i)\\bIran\\b" << "(?i)\\bIraq\\b" << "(?i)\\bJapan\\b" << "(?i)\\bJordan\\b" << "(?i)\\bKazakhstan\\b" << "(?i)\\bKoreaDPR\\b" << "(?i)\\bKoreaRepublic\\b" << "(?i)\\bKuwait\\b" << "(?i)\\bKyrgyzstan\\b" << "(?i)\\bLaos\\b" << "(?i)\\bLebanon\\b" << "(?i)\\bMacao\\b" << "(?i)\\bMalaysia\\b" << "(?i)\\bMaldives\\b" << "(?i)\\bMongolia\\b" << "(?i)\\bMyanmar\\b" << "(?i)\\bNepal\\b" << "(?i)\\bOman\\b" << "(?i)\\bPakistan\\b" << "(?i)\\bPalestinianAuthority\\b" << "(?i)\\bPhilippines\\b" << "(?i)\\bQatar\\b" << "(?i)\\bSaudiArabia\\b" << "(?i)\\bSingapore\\b" << "(?i)\\bSriLanka\\b" << "(?i)\\bSyria\\b" << "(?i)\\bTajikistan\\b" << "(?i)\\bThailand\\b" << "(?i)\\bTurkmenistan\\b" << "(?i)\\bUnitedArabEmirates\\b" << "(?i)\\bUzbekistan\\b" << "(?i)\\bVietnam\\b" << "(?i)\\bYemen\\b" << "(?i)\\bAmericanSamoa\\b" << "(?i)\\bAustralia\\b" << "(?i)\\bCookIslands\\b" << "(?i)\\bFiji\\b" << "(?i)\\bNewZealand\\b" << "(?i)\\bPapuaNewGuinea\\b" << "(?i)\\bSamoa\\b" << "(?i)\\bSolomonIslands\\b" << "(?i)\\bTahiti\\b" << "(?i)\\bTonga\\b" << "(?i)\\bVanuatu\\b" << "(?i)\\bGibraltar\\b" << "(?i)\\bMontenegro\\b" << "(?i)\\bGreenland\\b" << "(?i)\\bKosovo\\b" << "(?i)\\bNorthMacedonia\\b" << "(?i)\\bEswatini\\b" << "(?i)\\bCuracao\\b" << "(?i)\\bNewCaledonia\\b" << "(?i)\\bComoros\\b" << "(?i)\\bBonaire\\b" << "(?i)\\bFrenchGuiana\\b" << "(?i)\\bGuadeloupe\\b" << "(?i)\\bMartinique\\b" << "(?i)\\bSaintMartin\\b" << "(?i)\\bSintMaarten\\b" << "(?i)\\bReunion\\b" << "(?i)\\bSouthSudan\\b" << "(?i)\\bZanzibar\\b" << "(?i)\\bNorthernMarianaIslands\\b" << "(?i)\\bTimorLeste\\b" << "(?i)\\bKiribati\\b" << "(?i)\\bTuvalu\\b" << "(?i)\\bMicronesia\\b";
    foreach(const QString &pattern, enumPatterns) {
        rule.pattern = QRegularExpression(pattern);
        rule.format = enumFormat;
        highlightingRules.append(rule);
    }

    commandsFormat.setForeground(darkTheme ? QColor(220, 220, 220) : QColor(0, 0, 0));
    commandsFormat.setFontWeight(QFont::Bold);
    QStringList commandsPatterns;
    commandsPatterns
        << "\\bbuildCounter\\b"
        << "\\breserveAssessmentTeams\\b"
        << "\\bbuildUEFA5\\b"
        << "\\bgetChamp\\b"
        << "\\bgetEuropeanAssessmentTeams\\b"
        << "\\bgetUEFA5Tab\\b"
        << "\\bfillAssessmentReserves\\b"
        << "\\bgetUEFA5SureTab\\b"
        << "\\bgetChampOrRunnerUp\\b"
        << "\\bgetUEFA5SureUIC\\b"
        << "\\bgetTabXToY\\b"
        << "\\bgetTabSureXToYZ\\b"
        << "\\bgetTabLevelXToY\\b"
        << "\\bgetTabSpare\\b"
        << "\\bgetTabLevelStartXToY\\b"
        << "\\bgetEuropeanAssessmentCupwinner\\b"
        << "\\bgetUEFA5ChampOrFinalist\\b"
        << "\\bgetWinner\\b"
        << "\\bgetLoser\\b"
        << "\\bgetPool\\b"
        << "\\bgetNatUEFA5WithHost\\b"
        << "\\bgetNatUEFA5WithoutHost\\b"
        << "\\bgetNatSouthAmerica\\b"
        << "\\bgetNatAmerica\\b"
        << "\\bgetNatAfrica\\b"
        << "\\bgetNatAsia\\b"
        << "\\bgetNatOceania\\b"
        << "\\bgetHost\\b"
        << "\\bgetInternationalTabLevelXToY\\b"
        << "\\bgetInternationalSpare\\b"
        << "\\bgetRunnerUp\\b"
        << "\\bgetTabLevelIndoor\\b"
        << "\\bgetRelegatedTeams\\b"
        << "\\bgetInternationalTeams\\b"
        << "\\bgetCCFaWinner\\b"
        << "\\bgetCCSpare\\b"
        << "\\bgetChampCountryTeam\\b"
        << "\\bgetRandomNationalTeam\\b"
        << "\\bchangeTeamTypes\\b"
        << "\\bgetFairnessTeam\\b"
        << "\\bcopyLeagueData\\b"
        << "\\bgetNationalTeam\\b"
        << "\\bgetNationalTeamWithoutHost\\b"
        << "\\bshuffleTeams\\b"
        << "\\bget\\b"
        << "\\bgetAll\\b"
        << "\\bgetBottom\\b"
        << "\\bgetBottomAll\\b"
        << "\\bgetFromTo\\b"
        << "\\bgetBottomFromTo\\b"
        ;
    foreach(const QString &pattern, commandsPatterns) {
        rule.pattern = QRegularExpression(pattern);
        rule.format = commandsFormat;
        highlightingRules.append(rule);
    }

    definitionFormat.setFontWeight(QFont::Bold);
    definitionFormat.setForeground(darkTheme ? QColor(189, 99, 197) : QColor(128, 0, 128));


    directiveFormat.setForeground(darkTheme ? QColor(155, 155, 155) : QColor(75, 0, 130));
    rule.pattern = QRegularExpression("[#]+[a-zA-Z0-9_.]*");
    rule.format = directiveFormat;
    highlightingRules.append(rule);

    variableFormat.setFontWeight(QFont::Bold);
    variableFormat.setForeground(darkTheme ? QColor(86, 156, 214) : QColor(0, 0, 255));
    rule.pattern = QRegularExpression("[@]+[a-zA-Z0-9_.]*");
    rule.format = variableFormat;
    highlightingRules.append(rule);

    //sorterFormat.setFontWeight(QFont::Bold);
    sorterFormat.setForeground(darkTheme ? QColor(255, 60, 200) : QColor(255, 60, 200));
    rule.pattern = QRegularExpression("[%]+[a-zA-Z0-9_.]*");
    rule.format = sorterFormat;
    highlightingRules.append(rule);

    numberFormat.setFontWeight(QFont::Bold);
    numberFormat.setForeground(darkTheme ? QColor(181, 206, 168) : QColor(128, 0, 0));
    rule.pattern = QRegularExpression("\\b\\d+\\b");
    rule.format = numberFormat;
    highlightingRules.append(rule);

    xNumberFormat.setFontWeight(QFont::Bold);
    xNumberFormat.setForeground(darkTheme ? QColor(181, 206, 168) : QColor(128, 0, 0));
    rule.pattern = QRegularExpression("0[x,X]+[a-zA-Z0-9_.]*");
    rule.format = xNumberFormat;
    highlightingRules.append(rule);

    //uNumberFormat.setFontWeight(QFont::Bold);
    //uNumberFormat.setForeground(QColor(128, 0, 0));
    //rule.pattern = QRegularExpression("0[u,U]+[a-zA-Z0-9_.]*");
    //rule.format = uNumberFormat;
    //highlightingRules.append(rule);

    quotationFormat.setFontWeight(QFont::Bold);
    quotationFormat.setForeground(darkTheme ? QColor(214, 157, 133) : Qt::red);
    rule.pattern = QRegularExpression("\\\"(\\\\.|[^\\\"])*\\\"");
    rule.format = quotationFormat;
    highlightingRules.append(rule);

    singleLineCommentFormat.setForeground(darkTheme ? QColor(87, 166, 74) : Qt::darkGreen);
    rule.pattern = QRegularExpression("//[^\n]*");
    rule.format = singleLineCommentFormat;
    highlightingRules.append(rule);

    multiLineCommentFormat.setForeground(darkTheme ? QColor(87, 166, 74) : Qt::darkGreen);

    commentStartExpression = QRegularExpression("/\\*");
    commentEndExpression = QRegularExpression("\\*/");
}

void Highlighter::highlightBlock(const QString &text)
{
    foreach(const HighlightingRule &rule, highlightingRules) {
        QRegularExpressionMatchIterator matchIterator = rule.pattern.globalMatch(text);
        while (matchIterator.hasNext()) {
            QRegularExpressionMatch match = matchIterator.next();
            setFormat(match.capturedStart(), match.capturedLength(), rule.format);
        }

    }
    foreach(const QRegularExpression &pattern, additionalHighlightRules) {
        QRegularExpressionMatchIterator matchIterator = pattern.globalMatch(text);
        while (matchIterator.hasNext()) {
            QRegularExpressionMatch match = matchIterator.next();
            setFormat(match.capturedStart(), match.capturedLength(), definitionFormat);
        }
    }

    setCurrentBlockState(0);

    int startIndex = 0;
    if (previousBlockState() != 1)
        startIndex = text.indexOf(commentStartExpression);

    while (startIndex >= 0) {
        QRegularExpressionMatch match = commentEndExpression.match(text, startIndex);
        int endIndex = match.capturedStart();
        int commentLength = 0;
        if (endIndex == -1) {
            setCurrentBlockState(1);
            commentLength = text.length() - startIndex;
        }
        else {
            commentLength = endIndex - startIndex
                + match.capturedLength();
        }
        setFormat(startIndex, commentLength, multiLineCommentFormat);
        startIndex = text.indexOf(commentStartExpression, startIndex + commentLength);
    }
}
