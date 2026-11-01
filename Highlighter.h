#pragma once
#include <QSyntaxHighlighter>
#include <QRegularExpression>

class Highlighter : public QSyntaxHighlighter
{
    Q_OBJECT

public:
    Highlighter(bool darkTheme, QTextDocument *parent = 0);
    QVector<QRegularExpression> additionalHighlightRules;
protected:
    void highlightBlock(const QString &text) override;

private:
    struct HighlightingRule
    {
        QRegularExpression pattern;
        QTextCharFormat format;
    };
    QVector<HighlightingRule> highlightingRules;

    QRegularExpression commentStartExpression;
    QRegularExpression commentEndExpression;

    QTextCharFormat definitionFormat;
    QTextCharFormat directiveFormat;
    QTextCharFormat compTypesFormat;
    QTextCharFormat compRelTypesFormat;
    QTextCharFormat compOptionsFormat;
    QTextCharFormat variableFormat;
    QTextCharFormat sorterFormat;
    QTextCharFormat numberFormat;
    QTextCharFormat xNumberFormat;
    QTextCharFormat uNumberFormat;
    QTextCharFormat commandsFormat;
    QTextCharFormat enumFormat;
    QTextCharFormat singleLineCommentFormat;
    QTextCharFormat multiLineCommentFormat;
    QTextCharFormat quotationFormat;
};
