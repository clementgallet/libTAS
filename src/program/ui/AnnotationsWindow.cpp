/*
    Copyright 2015-2026 Clément Gallet <clement.gallet@ens-lyon.org>

    This file is part of libTAS.

    libTAS is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    libTAS is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with libTAS.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "AnnotationsWindow.h"

#include "Context.h"
#include "movie/MovieFile.h"

#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QVBoxLayout>

#include <QShortcut>

AnnotationsWindow::AnnotationsWindow(Context* c, MovieFile *m, QWidget *parent) : QDialog(parent), context(c), movie(m)
{
    setWindowTitle("Annotations");

    annotationText = new QPlainTextEdit();

    QDialogButtonBox *buttonBox = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel);

    connect(buttonBox, &QDialogButtonBox::accepted, this, &AnnotationsWindow::slotSave);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &AnnotationsWindow::reject);

    new QShortcut(QKeySequence("Ctrl+S"), this,
                  this, &AnnotationsWindow::slotSave);

    new QShortcut(QKeySequence("Ctrl+W"), this,
                  this, &AnnotationsWindow::slotSave);

    /* Create the main layout */
    QVBoxLayout *mainLayout = new QVBoxLayout;

    mainLayout->addWidget(annotationText);
    mainLayout->addWidget(buttonBox);

    setLayout(mainLayout);
    update();
}

QSize AnnotationsWindow::sizeHint() const
{
    return QSize(800, 400);
}

void AnnotationsWindow::update()
{
    const QString qann = QString(movie->annotations->text.c_str());
    annotationText->setPlainText(qann);
}

void AnnotationsWindow::clear()
{
    annotationText->setPlainText(QString());
}

void AnnotationsWindow::slotSave()
{
    const QString qann = annotationText->toPlainText();
    movie->annotations->text = qann.toStdString();
    movie->saveMovie();

    /* Close window */
    accept();
}
