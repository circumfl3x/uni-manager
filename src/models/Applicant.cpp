#include "Applicant.h"

Applicant::Applicant(const QString& name, const QString& country, int score, bool isOlympiad)
    : m_name(name), m_country(country), m_score(score), m_isOlympiadWinner(isOlympiad) {
}

QString Applicant::getName() const {
    return m_name;
}

QString Applicant::getCountry() const {
    return m_country;
}

int Applicant::getScore() const {
    return m_score;
}

bool Applicant::isOlympiadWinner() const {
    return m_isOlympiadWinner;
}

void Applicant::setName(const QString& name) {
    m_name = name;
}

void Applicant::setCountry(const QString& country) {
    m_country = country;
}

void Applicant::setScore(int score) {
    m_score = score;
}

void Applicant::setOlympiadWinner(bool value) {
    m_isOlympiadWinner = value;
}

void Applicant::setPreferences(const QVector<QString>& preferences) {
    m_preferences = preferences;
}

const QVector<QString>& Applicant::getPreferences() const {
    return m_preferences;
}