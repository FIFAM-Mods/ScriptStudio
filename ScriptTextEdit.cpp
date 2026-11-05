#include "ScriptTextEdit.h"
#include <QCompleter>
#include <QKeyEvent>
#include <QAbstractItemView>
#include <QtDebug>
#include <QApplication>
#include <QModelIndex>
#include <QAbstractItemModel>
#include <QScrollBar>

class LineNumberArea : public QWidget
{
public:
    LineNumberArea(TextEdit *editor) : QWidget(editor), mEditor(editor) {}
    QSize sizeHint() const override { return QSize(mEditor->lineNumberAreaWidth(), 0); }

protected:
    void paintEvent(QPaintEvent *e) override { mEditor->paintLineNumbers(e); }

private:
    TextEdit *mEditor;
};

TextEdit::TextEdit(QWidget *parent)
    : QTextEdit(parent), c(0)
{
    lineNumberArea = new LineNumberArea(this);
    connect(document(), &QTextDocument::blockCountChanged, this, &TextEdit::updateLineNumberAreaWidth);
    connect(verticalScrollBar(), &QScrollBar::valueChanged, lineNumberArea, QOverload<>::of(&QWidget::update));
    connect(this, &QTextEdit::cursorPositionChanged, lineNumberArea, QOverload<>::of(&QWidget::update));
    connect(this, &QTextEdit::textChanged, lineNumberArea, QOverload<>::of(&QWidget::update));
    // any edit or normal selection made outside of the column code (undo, Select All) ends the selection
    connect(document(), &QTextDocument::contentsChange, this, [this](int, int removed, int added) {
        if (rectActive && !rectEditing && (removed || added))
            clearRectSelection();
    });
    connect(this, &QTextEdit::selectionChanged, this, [this] {
        if (rectActive && !rectEditing && textCursor().hasSelection())
            clearRectSelection();
    });
    updateLineNumberAreaWidth();
}

TextEdit::~TextEdit()
{
}

void TextEdit::setCompleter(QCompleter *completer)
{
    if (c)
        QObject::disconnect(c, 0, this, 0);

    c = completer;

    if (!c)
        return;

    c->setWidget(this);
    c->setCompletionMode(QCompleter::PopupCompletion);
    c->setCaseSensitivity(Qt::CaseInsensitive);
    QObject::connect(c, SIGNAL(activated(QString)),
        this, SLOT(insertCompletion(QString)));
}

QCompleter *TextEdit::completer() const
{
    return c;
}

void TextEdit::insertCompletion(const QString& completion)
{
    if (c->widget() != this)
        return;
    QTextCursor tc = textCursor();
    int extra = completion.length() - c->completionPrefix().length();
    tc.movePosition(QTextCursor::Left);
    tc.movePosition(QTextCursor::EndOfWord);
    tc.insertText(completion.right(extra));
    setTextCursor(tc);
}

QString TextEdit::textUnderCursor() const
{
    QTextCursor tc = textCursor();
    tc.select(QTextCursor::WordUnderCursor);
    return tc.selectedText();
}

void TextEdit::focusInEvent(QFocusEvent *e)
{
    if (c)
        c->setWidget(this);
    QTextEdit::focusInEvent(e);
}

void TextEdit::keyPressEvent(QKeyEvent *e)
{
    if (handleRectKey(e))
        return;

    bool dontProcess = false;
    static QChar lastPressedKey = 0;
    if (e->key() == Qt::Key_BraceLeft) {
        QString text = toPlainText().left(textCursor().position());
        QString insText;
        if (!text.isEmpty() && !text.endsWith('\n') && !text.endsWith(' ') && !text.endsWith('\t'))
            insText = " ";
        insertPlainText(insText + "{}");
        QTextCursor tmpCursor = textCursor();
        tmpCursor.movePosition(QTextCursor::Left, QTextCursor::MoveAnchor, 1);
        setTextCursor(tmpCursor);
        lastPressedKey = '{';
        dontProcess = true;
    }
    else if (e->key() == Qt::Key_BraceRight) {
        if (lastPressedKey == '{') {
            QTextCursor tmpCursor = textCursor();
            tmpCursor.movePosition(QTextCursor::Right, QTextCursor::MoveAnchor, 1);
            setTextCursor(tmpCursor);
        }
        else
            insertPlainText("}");
        lastPressedKey = 0;
        dontProcess = true;
    }
    else if (e->key() == Qt::Key_BracketLeft) {
        insertPlainText("[]");
        QTextCursor tmpCursor = textCursor();
        tmpCursor.movePosition(QTextCursor::Left, QTextCursor::MoveAnchor, 1);
        setTextCursor(tmpCursor);
        lastPressedKey = '[';
        dontProcess = true;
    }
    else if (e->key() == Qt::Key_BracketRight) {
        if (lastPressedKey == '[') {
            QTextCursor tmpCursor = textCursor();
            tmpCursor.movePosition(QTextCursor::Right, QTextCursor::MoveAnchor, 1);
            setTextCursor(tmpCursor);
        }
        else
            insertPlainText("]");
        lastPressedKey = 0;
        dontProcess = true;
    }
    else if (e->key() == Qt::Key_ParenLeft) {
        insertPlainText("()");
        QTextCursor tmpCursor = textCursor();
        tmpCursor.movePosition(QTextCursor::Left, QTextCursor::MoveAnchor, 1);
        setTextCursor(tmpCursor);
        lastPressedKey = '(';
        dontProcess = true;
    }
    else if (e->key() == Qt::Key_ParenRight) {
        if (lastPressedKey == '(') {
            QTextCursor tmpCursor = textCursor();
            tmpCursor.movePosition(QTextCursor::Right, QTextCursor::MoveAnchor, 1);
            setTextCursor(tmpCursor);
        }
        else
            insertPlainText(")");
        lastPressedKey = 0;
        dontProcess = true;
    }
    else if (e->key() == Qt::Key_Backspace) {
        if (lastPressedKey == '{' || lastPressedKey == '[' || lastPressedKey == '(') {
            QString text = toPlainText();
            int lastPos = textCursor().position();
            text.remove(lastPos - 1, 2);
            setPlainText(text);
            QTextCursor tmpCursor2 = textCursor();
            tmpCursor2.setPosition(lastPos - 1);
            setTextCursor(tmpCursor2);
            lastPressedKey = 0;
            dontProcess = true;
        }
    }
    else if (e->key() != Qt::Key_Return && e->key() != Qt::Key_Enter)
        lastPressedKey = 0;

    if (c && c->popup()->isVisible()) {
        // The following keys are forwarded by the completer to the widget
        switch (e->key()) {
        case Qt::Key_Enter:
        case Qt::Key_Return:
        case Qt::Key_Escape:
        case Qt::Key_Tab:
        case Qt::Key_Backtab:
            e->ignore();
            return; // let the completer do default behavior
        default:
            break;
        }
    }

    bool isShortcut = ((e->modifiers() & Qt::ControlModifier) && e->key() == Qt::Key_E); // CTRL+E
    if (!c || !isShortcut) { // do not process the shortcut when we have a completer
        if (!dontProcess) {
            if (e->key() == Qt::Key_Return || e->key() == Qt::Key_Enter) {
                QString text = toPlainText().left(textCursor().position());
                QString lastLine;
                int lastNewLineIndex = text.lastIndexOf('\n');
                if (lastNewLineIndex == -1)
                    lastLine = text;
                else
                    lastLine = text.mid(lastNewLineIndex + 1);
                QString lastIdent;
                int lastSpace = lastLine.indexOf(QRegExp("\\S"));
                if (lastSpace == -1)
                    lastIdent = lastLine;
                else if (lastSpace != 0)
                    lastIdent = lastLine.mid(0, lastSpace);
                QString insText = "\n" + lastIdent;
                int lastPos = -1;
                if (text.endsWith('{')) {
                    insText += "    ";
                    if (lastPressedKey == '{') {
                        lastPos = textCursor().position() + insText.length();
                        insText += "\n" + lastIdent;
                    }
                }
                insertPlainText(insText);
                if (lastPos != -1) {
                    QTextCursor tmpCursor = textCursor();
                    tmpCursor.setPosition(lastPos);
                    setTextCursor(tmpCursor);
                }
                lastPressedKey = 0;
                dontProcess = true;
            }
            else
                QTextEdit::keyPressEvent(e);
        }
    }

    const bool ctrlOrShift = e->modifiers() & (Qt::ControlModifier | Qt::ShiftModifier);
    if (!c || (ctrlOrShift && e->text().isEmpty()))
        return;

    static QString eow("~!@#$%^&*()+{}|:\"<>?,./;'[]\\-="); // end of word
    bool hasModifier = (e->modifiers() != Qt::NoModifier) && !ctrlOrShift;
    QString completionPrefix = textUnderCursor();

    if (!isShortcut && (hasModifier || e->text().isEmpty() || completionPrefix.length() < 3
        || eow.contains(e->text().right(1)))) {
        c->popup()->hide();
        return;
    }

    if (completionPrefix != c->completionPrefix()) {
        c->setCompletionPrefix(completionPrefix);
        c->popup()->setCurrentIndex(c->completionModel()->index(0, 0));
    }
    QRect cr = cursorRect();
    cr.setWidth(c->popup()->sizeHintForColumn(0)
        + c->popup()->verticalScrollBar()->sizeHint().width());
    c->complete(cr); // popup it up!
}

// ---------------------------------------------------------------------------------------------
// Line numbers
// ---------------------------------------------------------------------------------------------

static QColor blendColors(QColor const &a, QColor const &b, qreal amount) {
    return QColor::fromRgbF(a.redF() + (b.redF() - a.redF()) * amount,
        a.greenF() + (b.greenF() - a.greenF()) * amount,
        a.blueF() + (b.blueF() - a.blueF()) * amount);
}

void TextEdit::setEditorFont(QFont const &font) {
    document()->setDefaultFont(font);
    updateLineNumberAreaWidth();
    if (rectActive)
        clearRectSelection();
    lineNumberArea->update();
    viewport()->update();
}

void TextEdit::setLineNumbersVisible(bool visible) {
    showLineNumbers = visible;
    lineNumberArea->setVisible(visible);
    updateLineNumberAreaWidth();
}

bool TextEdit::lineNumbersVisible() const {
    return showLineNumbers;
}

int TextEdit::lineNumberAreaWidth() const {
    int digits = qMax(3, QString::number(document()->blockCount()).length());
    return QFontMetrics(document()->defaultFont()).horizontalAdvance(QLatin1Char('9')) * digits + 12;
}

void TextEdit::updateLineNumberAreaWidth() {
    int width = showLineNumbers ? lineNumberAreaWidth() : 0;
    setViewportMargins(width, 0, 0, 0);
    QRect cr = contentsRect();
    lineNumberArea->setGeometry(cr.left(), cr.top(), width, cr.height());
    lineNumberArea->update();
}

void TextEdit::resizeEvent(QResizeEvent *e) {
    QTextEdit::resizeEvent(e);
    updateLineNumberAreaWidth();
}

void TextEdit::paintLineNumbers(QPaintEvent *e) {
    QPainter painter(lineNumberArea);
    QPalette const &pal = palette();
    painter.fillRect(e->rect(), blendColors(pal.color(QPalette::Base), pal.color(QPalette::Text), 0.06));
    painter.setPen(blendColors(pal.color(QPalette::Base), pal.color(QPalette::Text), 0.2));
    painter.drawLine(lineNumberArea->width() - 1, e->rect().top(), lineNumberArea->width() - 1, e->rect().bottom());
    painter.setFont(document()->defaultFont());

    QColor const numberColor = blendColors(pal.color(QPalette::Base), pal.color(QPalette::Text), 0.5);
    QColor const currentColor = pal.color(QPalette::Text);
    int const currentLine = textCursor().blockNumber();
    int const scroll = verticalScrollBar()->value();
    int const textWidth = lineNumberArea->width() - 6;
    QAbstractTextDocumentLayout *layout = document()->documentLayout();

    for (QTextBlock block = cursorForPosition(QPoint(0, 0)).block(); block.isValid(); block = block.next()) {
        QRectF const rect = layout->blockBoundingRect(block);
        int const top = qRound(rect.top()) - scroll;
        if (top > e->rect().bottom())
            break;
        if (top + qRound(rect.height()) >= e->rect().top()) {
            painter.setPen(block.blockNumber() == currentLine ? currentColor : numberColor);
            painter.drawText(0, top, textWidth, qRound(rect.height()), Qt::AlignRight | Qt::AlignVCenter, QString::number(block.blockNumber() + 1));
        }
    }
}

// ---------------------------------------------------------------------------------------------
// Rectangular selection: Alt+drag or Alt+Shift+arrows
// ---------------------------------------------------------------------------------------------

// Registered clipboard format used by Scintilla, so columns can be pasted to and from Notepad++.
static QString const RectMimeType = QStringLiteral("application/x-qt-windows-mime;value=\"MSDEVColumnSelect\"");

QTextLine TextEdit::textLine(QTextBlock const &block) const {
    document()->documentLayout()->blockBoundingRect(block); // makes sure the block is laid out
    QTextLayout *layout = block.layout();
    return (layout && layout->lineCount() > 0) ? layout->lineAt(0) : QTextLine();
}

qreal TextEdit::spaceWidth() const {
    return qMax<qreal>(1.0, QFontMetricsF(document()->defaultFont()).horizontalAdvance(QLatin1Char(' ')));
}

int TextEdit::columnAtX(QTextBlock const &block, qreal x) const {
    QTextLine line = textLine(block);
    return line.isValid() ? line.xToCursor(x, QTextLine::CursorBetweenCharacters) : 0;
}

qreal TextEdit::xAtColumn(QTextBlock const &block, int column) const {
    QTextLine line = textLine(block);
    return line.isValid() ? line.cursorToX(column) : 0;
}

// Moves x onto a character boundary, or onto the space grid past the end of the line.
qreal TextEdit::snapX(QTextBlock const &block, qreal x) const {
    qreal const endX = xAtColumn(block, block.length() - 1);
    if (x > endX)
        return endX + qRound((x - endX) / spaceWidth()) * spaceWidth();
    return xAtColumn(block, columnAtX(block, x));
}

void TextEdit::rectPointFromViewport(QPoint const &pos, int &line, qreal &x) const {
    QTextBlock block = cursorForPosition(pos).block();
    qreal const blockLeft = document()->documentLayout()->blockBoundingRect(block).left();
    line = block.blockNumber();
    x = snapX(block, qMax<qreal>(0.0, pos.x() + horizontalScrollBar()->value() - blockLeft));
}

void TextEdit::cursorLineAndX(int &line, qreal &x) const {
    QTextCursor tc = textCursor();
    line = tc.blockNumber();
    x = xAtColumn(tc.block(), tc.positionInBlock());
}

int TextEdit::rectTop() const { return qMin(rectAnchorLine, rectCaretLine); }
int TextEdit::rectBottom() const { return qMax(rectAnchorLine, rectCaretLine); }
qreal TextEdit::rectLeft() const { return qMin(rectAnchorX, rectCaretX); }
qreal TextEdit::rectRight() const { return qMax(rectAnchorX, rectCaretX); }

bool TextEdit::hasRectSelection() const {
    return rectActive;
}

QString TextEdit::rectSelectedText() const {
    QStringList lines;
    for (int i = rectTop(); i <= rectBottom(); i++) {
        QTextBlock block = document()->findBlockByNumber(i);
        int const left = columnAtX(block, rectLeft());
        lines.append(block.text().mid(left, columnAtX(block, rectRight()) - left));
    }
    return lines.join(QLatin1Char('\n'));
}

void TextEdit::updateRectDisplay() {
    QList<ExtraSelection> selections;
    if (rectActive) {
        for (int i = rectTop(); i <= rectBottom(); i++) {
            QTextBlock block = document()->findBlockByNumber(i);
            int const left = columnAtX(block, rectLeft());
            int const right = columnAtX(block, rectRight());
            if (left == right)
                continue;
            ExtraSelection selection;
            selection.cursor = QTextCursor(document());
            selection.cursor.setPosition(block.position() + left);
            selection.cursor.setPosition(block.position() + right, QTextCursor::KeepAnchor);
            selection.format.setBackground(palette().highlight());
            selection.format.setForeground(palette().highlightedText());
            selections.append(selection);
        }
    }
    setExtraSelections(selections);
    setCursorWidth(rectActive ? 0 : 1);
    viewport()->update();
}

void TextEdit::clearRectSelection() {
    rectActive = false;
    rectDragging = false;
    updateRectDisplay();
}

void TextEdit::moveTextCursorToRectCaret() {
    QTextBlock block = document()->findBlockByNumber(rectCaretLine);
    QTextCursor tc = textCursor();
    tc.setPosition(block.position() + columnAtX(block, rectCaretX));
    bool const wasEditing = rectEditing;
    rectEditing = true;
    setTextCursor(tc);
    rectEditing = wasEditing;
    ensureCursorVisible();
    lineNumberArea->update();
}

// Applied from the bottom up, so the positions of the earlier edits stay valid.
void TextEdit::applyLineEdits(QVector<LineEdit> const &edits) {
    QTextCursor tc(document());
    tc.beginEditBlock();
    for (int i = edits.size() - 1; i >= 0; i--) {
        tc.setPosition(edits[i].position);
        tc.setPosition(edits[i].position + edits[i].removeLength, QTextCursor::KeepAnchor);
        tc.insertText(edits[i].insertText);
    }
    tc.endEditBlock();
}

void TextEdit::copyRect() {
    auto mime = new QMimeData;
    mime->setText(rectSelectedText());
    mime->setData(RectMimeType, QByteArray(1, '\0'));
    QApplication::clipboard()->setMimeData(mime);
}

void TextEdit::deleteRect() {
    insertIntoRect(QString());
}

void TextEdit::insertIntoRect(QString const &text) {
    qreal const left = rectLeft();
    int firstLineColumn = 0;
    QVector<LineEdit> edits;
    for (int i = rectTop(); i <= rectBottom(); i++) {
        QTextBlock block = document()->findBlockByNumber(i);
        int const leftColumn = columnAtX(block, left);
        int const rightColumn = columnAtX(block, rectRight());
        QString insertion = text;
        // typing past the end of a short line keeps the column aligned
        if (!text.isEmpty()) {
            qreal const endX = xAtColumn(block, block.length() - 1);
            if (left > endX)
                insertion.prepend(QString(qRound((left - endX) / spaceWidth()), QLatin1Char(' ')));
        }
        if (i == rectTop())
            firstLineColumn = leftColumn + insertion.length();
        edits.append({ block.position() + leftColumn, rightColumn - leftColumn, insertion });
    }
    rectEditing = true;
    applyLineEdits(edits);
    QTextBlock first = document()->findBlockByNumber(rectTop());
    rectAnchorX = rectCaretX = text.isEmpty() ? left : xAtColumn(first, firstLineColumn);
    moveTextCursorToRectCaret();
    rectEditing = false;
    updateRectDisplay();
}

void TextEdit::deleteRectChar(bool backward) {
    QVector<LineEdit> edits;
    qreal newX = rectLeft();
    for (int i = rectTop(); i <= rectBottom(); i++) {
        QTextBlock block = document()->findBlockByNumber(i);
        int const column = columnAtX(block, rectLeft());
        if (backward) {
            if (rectLeft() > xAtColumn(block, block.length() - 1))
                continue; // past the end of this line: nothing to delete, only the column moves
            if (column > 0)
                edits.append({ block.position() + column - 1, 1, QString() });
        }
        else if (column < block.length() - 1)
            edits.append({ block.position() + column, 1, QString() });
    }
    if (backward) {
        QTextBlock first = document()->findBlockByNumber(rectTop());
        int const column = columnAtX(first, rectLeft());
        newX = qMax<qreal>(0.0, column > 0 ? xAtColumn(first, column - 1) : rectLeft() - spaceWidth());
    }
    rectEditing = true;
    applyLineEdits(edits);
    rectAnchorX = rectCaretX = newX;
    moveTextCursorToRectCaret();
    rectEditing = false;
    updateRectDisplay();
}

void TextEdit::pasteRectangular(QStringList const &lines, int line, qreal x) {
    QVector<LineEdit> edits;
    QString appended;
    int const blockCount = document()->blockCount();
    int lastColumn = 0;
    for (int i = 0; i < lines.size(); i++) {
        int const lineNumber = line + i;
        if (lineNumber < blockCount) {
            QTextBlock block = document()->findBlockByNumber(lineNumber);
            qreal const endX = xAtColumn(block, block.length() - 1);
            QString text = lines[i];
            if (x > endX && !text.isEmpty())
                text.prepend(QString(qRound((x - endX) / spaceWidth()), QLatin1Char(' ')));
            edits.append({ block.position() + columnAtX(block, x), 0, text });
        }
        else
            appended += QLatin1Char('\n') + QString(qRound(x / spaceWidth()), QLatin1Char(' ')) + lines[i];
        if (i == 0)
            lastColumn = columnAtX(document()->findBlockByNumber(line), x) + edits.first().insertText.length();
    }
    rectEditing = true;
    QTextCursor tc(document());
    tc.beginEditBlock();
    if (!appended.isEmpty()) {
        tc.movePosition(QTextCursor::End);
        tc.insertText(appended);
    }
    for (int i = edits.size() - 1; i >= 0; i--) {
        tc.setPosition(edits[i].position);
        tc.insertText(edits[i].insertText);
    }
    tc.endEditBlock();
    tc.setPosition(document()->findBlockByNumber(line).position() + lastColumn);
    setTextCursor(tc);
    rectEditing = false;
    ensureCursorVisible();
}

void TextEdit::pasteIntoRect() {
    QMimeData const *mime = QApplication::clipboard()->mimeData();
    if (!mime || !mime->hasText())
        return;
    QString text = mime->text();
    text.remove(QLatin1Char('\r'));
    if (mime->hasFormat(RectMimeType)) {
        int const line = rectTop();
        qreal const x = rectLeft();
        deleteRect();
        clearRectSelection();
        pasteRectangular(text.split(QLatin1Char('\n')), line, x);
    }
    else if (!text.contains(QLatin1Char('\n')))
        insertIntoRect(text);
    else {
        deleteRect();
        clearRectSelection();
        insertPlainText(text);
    }
}

void TextEdit::insertFromMimeData(const QMimeData *source) {
    if (source && source->hasText() && source->hasFormat(RectMimeType)) {
        QString text = source->text();
        text.remove(QLatin1Char('\r'));
        QTextCursor tc = textCursor();
        if (tc.hasSelection()) {
            tc.removeSelectedText();
            setTextCursor(tc);
        }
        int line;
        qreal x;
        cursorLineAndX(line, x);
        pasteRectangular(text.split(QLatin1Char('\n')), line, x);
        return;
    }
    QTextEdit::insertFromMimeData(source);
}

void TextEdit::extendRectWithKey(QKeyEvent *e) {
    if (!rectActive) {
        cursorLineAndX(rectAnchorLine, rectAnchorX);
        rectCaretLine = rectAnchorLine;
        rectCaretX = rectAnchorX;
        rectActive = true;
    }
    QTextBlock block = document()->findBlockByNumber(rectCaretLine);
    int const lineHeight = qMax(1, QFontMetrics(document()->defaultFont()).lineSpacing());
    int const pageLines = qMax(1, viewport()->height() / lineHeight);
    switch (e->key()) {
    case Qt::Key_Left: {
        int const column = columnAtX(block, rectCaretX);
        if (rectCaretX > xAtColumn(block, block.length() - 1))
            rectCaretX = qMax<qreal>(0.0, rectCaretX - spaceWidth());
        else if (column > 0)
            rectCaretX = xAtColumn(block, column - 1);
        break;
    }
    case Qt::Key_Right: {
        int const column = columnAtX(block, rectCaretX);
        if (column < block.length() - 1)
            rectCaretX = xAtColumn(block, column + 1);
        else
            rectCaretX += spaceWidth();
        break;
    }
    case Qt::Key_Up: rectCaretLine = qMax(0, rectCaretLine - 1); break;
    case Qt::Key_Down: rectCaretLine = qMin(document()->blockCount() - 1, rectCaretLine + 1); break;
    case Qt::Key_PageUp: rectCaretLine = qMax(0, rectCaretLine - pageLines); break;
    case Qt::Key_PageDown: rectCaretLine = qMin(document()->blockCount() - 1, rectCaretLine + pageLines); break;
    case Qt::Key_Home: rectCaretX = 0; break;
    case Qt::Key_End: rectCaretX = xAtColumn(block, block.length() - 1); break;
    default: break;
    }
    moveTextCursorToRectCaret();
    updateRectDisplay();
}

bool TextEdit::handleRectKey(QKeyEvent *e) {
    int const key = e->key();
    Qt::KeyboardModifiers const mods = e->modifiers();
    bool const isMoveKey = key == Qt::Key_Left || key == Qt::Key_Right || key == Qt::Key_Up || key == Qt::Key_Down
        || key == Qt::Key_Home || key == Qt::Key_End || key == Qt::Key_PageUp || key == Qt::Key_PageDown;

    if (isMoveKey && (mods & Qt::AltModifier) && (mods & Qt::ShiftModifier)) {
        if (c)
            c->popup()->hide();
        extendRectWithKey(e);
        return true;
    }
    if (!rectActive)
        return false;
    if (key == Qt::Key_Shift || key == Qt::Key_Control || key == Qt::Key_Alt || key == Qt::Key_Meta || key == Qt::Key_AltGr)
        return true;
    if (key == Qt::Key_Escape) {
        moveTextCursorToRectCaret();
        clearRectSelection();
        return true;
    }

    bool const ctrl = mods & Qt::ControlModifier;
    bool const shift = mods & Qt::ShiftModifier;
    bool const alt = mods & Qt::AltModifier;
    if ((ctrl && !alt && key == Qt::Key_C) || (ctrl && key == Qt::Key_Insert)) {
        copyRect();
        return true;
    }
    if ((ctrl && !alt && key == Qt::Key_X) || (shift && key == Qt::Key_Delete)) {
        copyRect();
        deleteRect();
        return true;
    }
    if ((ctrl && !alt && key == Qt::Key_V) || (shift && key == Qt::Key_Insert)) {
        pasteIntoRect();
        return true;
    }
    if (key == Qt::Key_Backspace || key == Qt::Key_Delete) {
        if (rectLeft() != rectRight())
            deleteRect();
        else
            deleteRectChar(key == Qt::Key_Backspace);
        return true;
    }
    if (key == Qt::Key_Return || key == Qt::Key_Enter) {
        deleteRect();
        clearRectSelection();
        return false;
    }

    // Ctrl+Alt is how AltGr arrives on Windows, so it still types
    bool const isCommand = ctrl != alt;
    QString const text = e->text();
    if (!isCommand && !text.isEmpty() && (text.at(0).isPrint() || text.at(0) == QLatin1Char('\t'))) {
        insertIntoRect(text);
        return true;
    }

    moveTextCursorToRectCaret();
    clearRectSelection();
    return false;
}

void TextEdit::mousePressEvent(QMouseEvent *e) {
    if (e->button() == Qt::LeftButton && (e->modifiers() & Qt::AltModifier)) {
        if (c)
            c->popup()->hide();
        if (!(rectActive && (e->modifiers() & Qt::ShiftModifier))) {
            rectPointFromViewport(e->pos(), rectAnchorLine, rectAnchorX);
            rectActive = true;
        }
        rectPointFromViewport(e->pos(), rectCaretLine, rectCaretX);
        rectDragging = true;
        moveTextCursorToRectCaret();
        updateRectDisplay();
        e->accept();
        return;
    }
    if (rectActive) {
        if (e->button() == Qt::RightButton) {
            e->accept();
            return;
        }
        clearRectSelection();
    }
    QTextEdit::mousePressEvent(e);
}

void TextEdit::mouseMoveEvent(QMouseEvent *e) {
    if (rectDragging) {
        rectPointFromViewport(e->pos(), rectCaretLine, rectCaretX);
        moveTextCursorToRectCaret();
        updateRectDisplay();
        e->accept();
        return;
    }
    QTextEdit::mouseMoveEvent(e);
}

void TextEdit::mouseReleaseEvent(QMouseEvent *e) {
    if (rectDragging) {
        rectDragging = false;
        e->accept();
        return;
    }
    QTextEdit::mouseReleaseEvent(e);
}

void TextEdit::paintEvent(QPaintEvent *e) {
    QTextEdit::paintEvent(e);
    if (!rectActive)
        return;
    // the column caret; the normal cursor is hidden while the selection is active
    QPainter painter(viewport());
    painter.setPen(palette().color(QPalette::Text));
    QAbstractTextDocumentLayout *layout = document()->documentLayout();
    int const scrollX = horizontalScrollBar()->value();
    int const scrollY = verticalScrollBar()->value();
    for (int i = rectTop(); i <= rectBottom(); i++) {
        QTextBlock block = document()->findBlockByNumber(i);
        QRectF const rect = layout->blockBoundingRect(block);
        int const top = qRound(rect.top()) - scrollY;
        int const bottom = qRound(rect.bottom()) - scrollY;
        if (bottom < e->rect().top() || top > e->rect().bottom())
            continue;
        int const x = qRound(rect.left() + rectCaretX) - scrollX;
        painter.drawLine(x, top, x, bottom);
    }
}

void TextEdit::contextMenuEvent(QContextMenuEvent *e) {
    if (!rectActive) {
        QTextEdit::contextMenuEvent(e);
        return;
    }
    QMenu menu(this);
    QAction *cutAction = menu.addAction("Cut");
    QAction *copyAction = menu.addAction("Copy");
    QAction *pasteAction = menu.addAction("Paste");
    QAction *deleteAction = menu.addAction("Delete");
    QAction *chosen = menu.exec(e->globalPos());
    if (chosen == cutAction) {
        copyRect();
        deleteRect();
    }
    else if (chosen == copyAction)
        copyRect();
    else if (chosen == pasteAction)
        pasteIntoRect();
    else if (chosen == deleteAction)
        deleteRect();
}
