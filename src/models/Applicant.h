#pragma once

#include <QString>

class Applicant {
public:
    
    Applicant() = default;
    Applicant(const QString& name, const QString& country, int score, bool isOlympiad = false);

    
    QString getName() const;
    QString getCountry() const;
    int getScore() const;
    bool isOlympiadWinner() const;

    void setName(const QString& name);
    void setCountry(const QString& country);
    void setScore(int score);
    void setOlympiadWinner(bool value);

private:
    QString m_name;
    QString m_country;
    int m_score = 0;
    bool m_isOlympiadWinner = false; 
};