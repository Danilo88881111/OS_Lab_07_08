#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QProcess>
#include <QSysInfo>
#include <QFileDialog>
#include <QSaveFile>
#include <QMessageBox>
#include <QClipboard>
#include <QDateTime>
#include <QStringList>

QString runCommand(const QString &program,
                   const QStringList &arguments)
{
    QProcess process;

    process.start(program, arguments);

    if (!process.waitForFinished(3000)) {
        return "Помилка виконання: " + program;
    }

    if (process.exitStatus() != QProcess::NormalExit ||
        process.exitCode() != 0) {
        return "Помилка команди: " + program;
    }

    return QString::fromLocal8Bit(
        process.readAllStandardOutput()
    ).trimmed();
}

QString getSystemInfo()
{
    QString info;

    info += "ІНФОРМАЦІЯ ПРО СИСТЕМУ\n";
    info += "============================\n\n";

    info += "Операційна система: ";
    info += QSysInfo::prettyProductName() + "\n\n";

    info += "Назва ядра: ";
    info += runCommand("uname", {"-s"}) + "\n";

    info += "Версія ядра: ";
    info += runCommand("uname", {"-r"}) + "\n";

    info += "Архітектура: ";
    info += runCommand("uname", {"-m"}) + "\n\n";

    info += "Час роботи системи: ";
    info += runCommand("uptime", {"-p"}) + "\n\n";

    info += "Дата та час оновлення: ";
    info += QDateTime::currentDateTime()
                .toString("dd.MM.yyyy HH:mm:ss");

    return info;
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;

    window.setWindowTitle(
        "System Information — Супрунець Д.С."
    );

    window.resize(750, 480);

    QLabel *title = new QLabel(
        "Інформація про систему"
    );

    title->setAlignment(Qt::AlignCenter);

    title->setStyleSheet(
        "font-size: 24px;"
        "font-weight: bold;"
        "padding: 10px;"
    );

    QLabel *subtitle = new QLabel(
        "Linux System Monitor | Варіант №8"
    );

    subtitle->setAlignment(Qt::AlignCenter);

    QTextEdit *textEdit = new QTextEdit;

    textEdit->setReadOnly(true);

    textEdit->setStyleSheet(
        "font-size: 15px;"
        "padding: 10px;"
    );

    QPushButton *refreshButton =
        new QPushButton("Оновити");

    QPushButton *copyButton =
        new QPushButton("Копіювати");

    QPushButton *saveButton =
        new QPushButton("Зберегти звіт");

    refreshButton->setMinimumHeight(40);
    copyButton->setMinimumHeight(40);
    saveButton->setMinimumHeight(40);

    QLabel *author = new QLabel(
        "Розробник: Супрунець Д.С."
    );

    author->setAlignment(Qt::AlignCenter);

    QHBoxLayout *buttons = new QHBoxLayout;

    buttons->addWidget(refreshButton);
    buttons->addWidget(copyButton);
    buttons->addWidget(saveButton);

    QVBoxLayout *layout = new QVBoxLayout;

    layout->addWidget(title);
    layout->addWidget(subtitle);
    layout->addWidget(textEdit);
    layout->addLayout(buttons);
    layout->addWidget(author);

    window.setLayout(layout);

    QObject::connect(
        refreshButton,
        &QPushButton::clicked,
        [&]() {
            textEdit->setPlainText(getSystemInfo());
        }
    );

    QObject::connect(
        copyButton,
        &QPushButton::clicked,
        [&]() {
            QApplication::clipboard()->setText(
                textEdit->toPlainText()
            );

            QMessageBox::information(
                &window,
                "Копіювання",
                "Інформацію скопійовано!"
            );
        }
    );

    QObject::connect(
        saveButton,
        &QPushButton::clicked,
        [&]() {
            QString fileName =
                QFileDialog::getSaveFileName(
                    &window,
                    "Зберегти звіт",
                    "system_report.txt",
                    "Text files (*.txt)"
                );

            if (fileName.isEmpty()) {
                return;
            }

            if (!fileName.endsWith(
                    ".txt", Qt::CaseInsensitive)) {
                fileName += ".txt";
            }

            QSaveFile file(fileName);

            if (!file.open(QIODevice::WriteOnly)) {
                QMessageBox::critical(
                    &window,
                    "Помилка",
                    "Не вдалося відкрити файл!"
                );

                return;
            }

            QByteArray data =
                textEdit->toPlainText().toUtf8();

            if (file.write(data) != data.size() ||
                !file.commit()) {
                QMessageBox::critical(
                    &window,
                    "Помилка",
                    "Не вдалося зберегти файл!"
                );

                return;
            }

            QMessageBox::information(
                &window,
                "Збереження",
                "Звіт успішно збережено!"
            );
        }
    );

    textEdit->setPlainText(getSystemInfo());

    window.show();

    return app.exec();
}
