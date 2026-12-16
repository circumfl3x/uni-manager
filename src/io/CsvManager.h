#pragma once

#include <QString>
#include <QVector>
#include "models/Applicant.h"
#include "models/University.h"

class CsvManager {
public:
    // Абитуриенты
    static bool exportApplicants(const QVector<Applicant>& applicants, const QString& filePath);
    static QVector<Applicant> importApplicants(const QString& filePath, QString& errorMsg);

    // Университеты
    static bool exportUniversities(const QVector<University>& universities, const QString& filePath);
    static QVector<University> importUniversities(const QString& filePath, QString& errorMsg);
};