#include "ScriptTextEdit.h"
#include <QCompleter>
#include <QKeyEvent>
#include <QAbstractItemView>
#include <QtDebug>
#include <QApplication>
#include <QModelIndex>
#include <QAbstractItemModel>
#include <QScrollBar>

TextEdit::TextEdit(QWidget *parent)
    : QTextEdit(parent), c(0)
{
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

void TextEdit::mousePressEvent(QMouseEvent *e) {
    QTextEdit::mousePressEvent(e);
}
