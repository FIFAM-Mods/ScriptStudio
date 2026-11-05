#pragma once
#include <QtWidgets>

class QCompleter;

class TextEdit : public QTextEdit
{
    Q_OBJECT

public:
    TextEdit(QWidget *parent = 0);
    ~TextEdit();

    void setCompleter(QCompleter *c);
    QCompleter *completer() const;

    void setEditorFont(QFont const &font);
    void setLineNumbersVisible(bool visible);
    bool lineNumbersVisible() const;
    int lineNumberAreaWidth() const;
    void paintLineNumbers(QPaintEvent *e);

    bool hasRectSelection() const;
    QString rectSelectedText() const;

protected:
    void keyPressEvent(QKeyEvent *e) override;
    void focusInEvent(QFocusEvent *e) override;
    void mousePressEvent(QMouseEvent *e) override;
    void mouseMoveEvent(QMouseEvent *e) override;
    void mouseReleaseEvent(QMouseEvent *e) override;
    void resizeEvent(QResizeEvent *e) override;
    void paintEvent(QPaintEvent *e) override;
    void contextMenuEvent(QContextMenuEvent *e) override;
    void insertFromMimeData(const QMimeData *source) override;

private slots:
    void insertCompletion(const QString &completion);
    void updateLineNumberAreaWidth();

private:
    QString textUnderCursor() const;

    // Rectangular selection. Horizontal positions are pixels from the start of the line,
    // so the selection stays aligned with tabs and in proportional fonts.
    struct LineEdit {
        int position;
        int removeLength;
        QString insertText;
    };

    QTextLine textLine(QTextBlock const &block) const;
    qreal spaceWidth() const;
    int columnAtX(QTextBlock const &block, qreal x) const;
    qreal xAtColumn(QTextBlock const &block, int column) const;
    qreal snapX(QTextBlock const &block, qreal x) const;
    void rectPointFromViewport(QPoint const &pos, int &line, qreal &x) const;
    void cursorLineAndX(int &line, qreal &x) const;
    int rectTop() const;
    int rectBottom() const;
    qreal rectLeft() const;
    qreal rectRight() const;
    void updateRectDisplay();
    void clearRectSelection();
    void moveTextCursorToRectCaret();
    void applyLineEdits(QVector<LineEdit> const &edits);
    bool handleRectKey(QKeyEvent *e);
    void extendRectWithKey(QKeyEvent *e);
    void copyRect();
    void deleteRect();
    void deleteRectChar(bool backward);
    void insertIntoRect(QString const &text);
    void pasteIntoRect();
    void pasteRectangular(QStringList const &lines, int line, qreal x);

private:
    QCompleter *c;
    QWidget *lineNumberArea = nullptr;
    bool showLineNumbers = true;

    bool rectActive = false;
    bool rectDragging = false;
    bool rectEditing = false;
    int rectAnchorLine = 0;
    int rectCaretLine = 0;
    qreal rectAnchorX = 0;
    qreal rectCaretX = 0;
};
