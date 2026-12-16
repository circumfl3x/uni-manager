#include "DistributionManager.h"
#include <algorithm>

DistributionManager::DistributionManager() {
    m_universities.append(University("ИТМО", 297, 2));
    m_universities.append(University("ЛЭТИ", 271, 3));
    m_universities.append(University("СПбГУ", 289, 4));
    
    m_applicants.append(Applicant("Иван Иванов", "Казахстан", 300));
    m_applicants.append(Applicant("Анна Смирнова", "Беларусь", 295));
    m_applicants.append(Applicant("Биннадий Аристархович", "Курляндия", 200, true));
    m_applicants.append(Applicant("Пол Кагаме", "Руанда", 285));
    m_applicants.append(Applicant("Алёна Коптева", "Россия", 260));
    m_applicants.append(Applicant("Алексей Смирнов", "Беларусь", 299, true));
}


void DistributionManager::addApplicant(const Applicant& app) {
    m_applicants.append(app);
}

void DistributionManager::clearApplicants() {
    m_applicants.clear();
}

const QVector<Applicant>& DistributionManager::getApplicants() const {
    return m_applicants;
}

const QVector<University>& DistributionManager::getUniversities() const {
    return m_universities;
}

QVector<Applicant>& DistributionManager::getApplicantsMutable() {
    return m_applicants;
}

void DistributionManager::addApplicants(const QVector<Applicant>& apps) {
    m_applicants.append(apps);
}

void DistributionManager::clearUniversities() {
    m_universities.clear();
}

QVector<QPair<QString, QString>> DistributionManager::runDistribution() {
    for (auto& uni : m_universities) {
        uni.reset();
    }

    // Разделяем олимпиадников и обычных
    QVector<Applicant> olympiadApps;
    QVector<Applicant> regularApps;

    for (const auto& app : m_applicants) {
        if (app.isOlympiadWinner()) {
            olympiadApps.append(app);
        } else {
            regularApps.append(app);
        }
    }

    // Сортируем обычных по баллу (стабильная сортировка)
    std::sort(regularApps.begin(), regularApps.end(), 
        [](const Applicant& a, const Applicant& b) {
            if (a.getScore() != b.getScore())
                return a.getScore() > b.getScore();
            return a.getName() < b.getName();
        }
    );

    QVector<QPair<QString, QString>> results;

    // Сначала распределяем олимпиадников (вне конкурса)
    for (const auto& app : olympiadApps) {
        bool isEnrolled = false;
        QString fullName = app.getName() + " (" + app.getCountry() + ") [БВИ]";

        for (auto& uni : m_universities) {
            if (uni.hasSpace()) { // Игнорируем проходной балл!
                uni.enrollStudent();
                results.append({fullName, uni.getName()});
                isEnrolled = true;
                break;
            }
        }

        if (!isEnrolled) {
            results.append({fullName, "Не зачислен"});
        }
    }

    // Потом распределяем обычных
    for (const auto& app : regularApps) {
        bool isEnrolled = false;
        QString fullName = app.getName() + " (" + app.getCountry() + ")";

        for (auto& uni : m_universities) {
            if (uni.isPassing(app.getScore()) && uni.hasSpace()) {
                uni.enrollStudent();
                results.append({fullName, uni.getName()});
                isEnrolled = true;
                break;
            }
        }

        if (!isEnrolled) {
            results.append({fullName, "Не зачислен"});
        }
    }

    return results;
}
// реализация изменения приоритета кнопками
void DistributionManager::moveUniversityUp(int index) {
    if (index > 0 && index < m_universities.size()) {
        std::swap(m_universities[index], m_universities[index - 1]);
    }
}

void DistributionManager::moveUniversityDown(int index) {
    if (index >= 0 && index < m_universities.size() - 1) {
        std::swap(m_universities[index], m_universities[index + 1]);
    }
}

void DistributionManager::insertUniversity(int index, const University& uni) {
    // Если приоритет больше, чем всего вузов, ставим в конец
    if (index > m_universities.size()) {
        index = m_universities.size();
    }
    // Если меньше нуля, ставим в начало
    if (index < 0) {
        index = 0;
    }
    m_universities.insert(index, uni);
}