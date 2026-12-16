#pragma once

#include <QString>
#include <QVector>

class Applicant {
public:
    
    Applicant() = default;
    Applicant(const QString& name, const QString& country, int score, bool isOlympiad = false);

    
    QString getName() const;
    QString getCountry() const;
    int getScore() const;
    bool isOlympiadWinner() const;
    const QVector<QString>& getPreferences() const;


    void setName(const QString& name);
    void setCountry(const QString& country);
    void setScore(int score);
    void setOlympiadWinner(bool value);
    void setPreferences(const QVector<QString>& preferences);


private:
    QString m_name;
    QString m_country;
    int m_score = 0;
    bool m_isOlympiadWinner = false;
    QVector<QString> m_preferences; // Список названий вузов в порядке приоритета 
};