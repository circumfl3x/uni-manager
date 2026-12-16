#pragma once

#include <QVector>
#include <QPair>
#include <QString>
#include <QMap>
#include "models/Applicant.h"
#include "models/University.h"

class DistributionManager {
public:
    DistributionManager();

    void addApplicant(const Applicant& app);
    void addApplicants(const QVector<Applicant>& apps);
    void clearApplicants();
    const QVector<Applicant>& getApplicants() const;
    void insertUniversity(int index, const University& uni);
    bool hasUniversity(const QString& name) const;
    const QVector<University>& getUniversities() const;
    QVector<Applicant>& getApplicantsMutable();
    void clearUniversities();


    // изменение приоритета
    void moveUniversityUp(int index);
    void moveUniversityDown(int index);

    QVector<QPair<QString, QString>> runDistribution();
    QVector<QPair<QString, QString>> runGaleShapley();

private:
    QVector<Applicant> m_applicants;
    QVector<University> m_universities;
};