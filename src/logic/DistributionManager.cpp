#include "DistributionManager.h"
#include <algorithm>


DistributionManager::DistributionManager() {
    m_universities.append(University("ИТМО", 297, 2));
    m_universities.append(University("ЛЭТИ", 271, 3));
    m_universities.append(University("СПбГУ", 289, 4));
    
    Applicant ivan("Иван Иванов", "Казахстан", 300);
    ivan.setPreferences({"СПбГУ", "ЛЭТИ"});
    m_applicants.append(ivan);
    
    Applicant anna("Анна Смирнова", "Беларусь", 295);
    anna.setPreferences({"СПбГУ", "ЛЭТИ"});
    m_applicants.append(anna);
    
    Applicant binnadiy("Биннадий Аристархович", "Курляндия", 200, true);
    binnadiy.setPreferences({"ЛЭТИ", "СПбГУ"});
    m_applicants.append(binnadiy);
    
    Applicant pol("Пол Кагаме", "Руанда", 285);
    pol.setPreferences({"СПбГУ", "ЛЭТИ"});
    m_applicants.append(pol);
    
    Applicant alena("Алёна Коптева", "Россия", 260);
    alena.setPreferences({"ЛЭТИ", "СПбГУ"});
    m_applicants.append(alena);
    
    Applicant alexey("Алексей Смирнов", "Беларусь", 299, true);
    alexey.setPreferences({"СПбГУ", "ЛЭТИ"});
    m_applicants.append(alexey);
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

bool DistributionManager::hasUniversity(const QString& name) const {
    for (const auto& uni : m_universities) {
        if (uni.getName() == name) {
            return true;
        }
    }
    return false;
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

QVector<QPair<QString, QString>> DistributionManager::runGaleShapley() {
    // Сброс счетчиков
    for (auto& uni : m_universities) {
        uni.reset();
    }

    // Структуры для отслеживания состояния
    QMap<QString, int> uniEnrolled; // Название вуза -> количество зачисленных
    for (const auto& uni : m_universities) {
        uniEnrolled[uni.getName()] = 0;
    }

    // Для каждого вуза храним список зачисленных (по убыванию балла)
    QMap<QString, QVector<QPair<int, QString>>> uniStudents; // Название -> [(балл, ФИО)]

    // Индексы предложений для каждого студента
    QMap<QString, int> proposalIndex; // ФИО -> индекс следующего вуза в списке предпочтений
    for (const auto& app : m_applicants) {
        proposalIndex[app.getName()] = 0;
    }

    // Очередь свободных студентов
    QVector<QString> freeApplicants;
    for (const auto& app : m_applicants) {
        freeApplicants.append(app.getName());
    }

    // Алгоритм Гейла-Шепли
    while (!freeApplicants.isEmpty()) {
        QString applicantName = freeApplicants.first();
        freeApplicants.removeFirst();

        // Найти абитуриента по имени
        Applicant* applicant = nullptr;
        for (auto& app : m_applicants) {
            if (app.getName() == applicantName) {
                applicant = &app;
                break;
            }
        }

        if (!applicant) continue;

        // Если все предпочтения исчерпаны
        if (proposalIndex[applicantName] >= applicant->getPreferences().size()) {
            continue; // Студент не зачислен
        }

        // Следующий вуз в списке предпочтений
        QString uniName = applicant->getPreferences()[proposalIndex[applicantName]];
        proposalIndex[applicantName]++;

        // Найти университет
        University* university = nullptr;
        for (auto& uni : m_universities) {
            if (uni.getName() == uniName) {
                university = &uni;
                break;
            }
        }

        if (!university) continue; // Вуз не найден

        // Проверка условий
        bool hasSpace = uniEnrolled[uniName] < university->getSeats();
        bool isPassing = university->isPassing(applicant->getScore());

        if (hasSpace && isPassing) {
            // Вуз принимает студента
            uniEnrolled[uniName]++;
            uniStudents[uniName].append({applicant->getScore(), applicantName});
            // Сортируем по убыванию балла
            std::sort(uniStudents[uniName].begin(), uniStudents[uniName].end(),
                [](const QPair<int, QString>& a, const QPair<int, QString>& b) {
                    return a.first > b.first;
                });
        } else if (isPassing) {
            // Вуз заполнен, но студент проходит по баллу
            // Проверяем, есть ли студент с меньшим баллом
            auto& students = uniStudents[uniName];
            if (!students.isEmpty() && students.last().first < applicant->getScore()) {
                // Отчисляем студента с наименьшим баллом
                QString rejectedName = students.last().second;
                students.removeLast();
                uniEnrolled[uniName]--;

                // Добавляем текущего студента
                students.append({applicant->getScore(), applicantName});
                std::sort(students.begin(), students.end(),
                    [](const QPair<int, QString>& a, const QPair<int, QString>& b) {
                        return a.first > b.first;
                    });

                // Отчисленный студент становится свободным
                freeApplicants.append(rejectedName);
            } else {
                // Текущий студент не проходит, становится свободным
                freeApplicants.append(applicantName);
            }
        } else {
            // Студент не проходит по баллу
            freeApplicants.append(applicantName);
        }
    }

// Формируем результаты
QVector<QPair<QString, QString>> results;
QMap<QString, bool> enrolled;

for (auto it = uniStudents.constBegin(); it != uniStudents.constEnd(); ++it) {
    QString uniName = it.key();
    const auto& students = it.value();
    
    for (const auto& student : students) {
        results.append({student.second, uniName});
        enrolled[student.second] = true;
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