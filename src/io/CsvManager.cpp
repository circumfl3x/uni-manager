#include "CsvManager.h"
#include <QFile>
#include <QTextStream>

bool CsvManager::exportApplicants(const QVector<Applicant>& applicants, const QString& filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return false;

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);
    
    out << "Name;Country;Score;IsOlympiad\n";
    for (const auto& app : applicants) {
        out << app.getName() << ";" 
            << app.getCountry() << ";" 
            << app.getScore() << ";" 
            << (app.isOlympiadWinner() ? 1 : 0) << "\n";
    }
    return true;
}

QVector<Applicant> CsvManager::importApplicants(const QString& filePath, QString& errorMsg) {
    QVector<Applicant> applicants;
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        errorMsg = "Не удалось открыть файл";
        return applicants;
    }

    QTextStream in(&file);
    in.setEncoding(QStringConverter::Utf8); 

    in.readLine(); // Пропускаем заголовок

    int lineNum = 1;
    while (!in.atEnd()) {
        lineNum++;
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        QStringList parts = line.split(';');
        if (parts.size() < 4) {
            errorMsg = QString("Ошибка в строке %1: неверный формат").arg(lineNum);
            return QVector<Applicant>();
        }

        bool ok;
        int score = parts[2].toInt(&ok);
        if (!ok) {
            errorMsg = QString("Ошибка в строке %1: неверный балл").arg(lineNum);
            return QVector<Applicant>();
        }

        applicants.append(Applicant(parts[0], parts[1], score, parts[3].toInt() == 1));
    }
    return applicants;
}


bool CsvManager::exportUniversities(const QVector<University>& universities, const QString& filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return false;

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);
    
    out << "Name;PassingScore;Seats\n";
    for (const auto& uni : universities) {
        out << uni.getName() << ";" 
            << uni.getPassingScore() << ";" 
            << uni.getSeats() << "\n";
    }
    return true;
}

QVector<University> CsvManager::importUniversities(const QString& filePath, QString& errorMsg) {
    QVector<University> universities;
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        errorMsg = "Не удалось открыть файл";
        return universities;
    }

    QTextStream in(&file);
    in.setEncoding(QStringConverter::Utf8);

    in.readLine();

    int lineNum = 1;
    while (!in.atEnd()) {
        lineNum++;
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        QStringList parts = line.split(';');
        if (parts.size() < 3) {
            errorMsg = QString("Ошибка в строке %1: неверный формат").arg(lineNum);
            return QVector<University>();
        }

        // Проверка на дубликат внутри файла
        for (const auto& existing : universities) {
            if (existing.getName() == parts[0]) {
                errorMsg = QString("Ошибка в строке %1: дубликат вуза '%2'").arg(lineNum).arg(parts[0]);
                return QVector<University>();
            }
        }

        bool okScore, okSeats;
        int score = parts[1].toInt(&okScore);
        int seats = parts[2].toInt(&okSeats);

        if (!okScore || !okSeats) {
            errorMsg = QString("Ошибка в строке %1: неверные числа").arg(lineNum);
            return QVector<University>();
        }

        universities.append(University(parts[0], score, seats));
    }
    return universities;
}