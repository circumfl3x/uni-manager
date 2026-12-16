#include "DataGenerator.h"
#include <QRandomGenerator>
#include <random>

QVector<Applicant> DataGenerator::generate(int count) {
    QVector<Applicant> generated;
    generated.reserve(count);

    QStringList firstNames = {"Александр", "Мария", "Дмитрий", "Анна", "Иван", 
                              "Елена", "Сергей", "Ольга", "Андрей", "Татьяна", 
                              "Джон", "Аиша", "Чэнь", "Амир", "Луис"};
    QStringList lastNames = {"Иванов", "Смирнов", "Кузнецов", "Попов", "Васильев", 
                             "Петров", "Соколов", "Михайлов", "Новиков", "Федоров"};
    QStringList countries = {"Казахстан", "Беларусь", "Руанда", "Россия", 
                             "Китай", "Индия", "Бразилия", "Египет", "Турция"};
    QStringList universities = {"ЛЭТИ", "СПбГУ", "ИТМО"};

    for (int i = 0; i < count; ++i) {
        QString name = firstNames[QRandomGenerator::global()->bounded(firstNames.size())] + " " +
                       lastNames[QRandomGenerator::global()->bounded(lastNames.size())];
        QString country = countries[QRandomGenerator::global()->bounded(countries.size())];
        int score = QRandomGenerator::global()->bounded(150, 301);
        bool isOlympiad = QRandomGenerator::global()->bounded(100) < 10;

        Applicant app(name, country, score, isOlympiad);
        
        int prefCount = QRandomGenerator::global()->bounded(1, 4);
        QVector<QString> shuffled = universities;
        std::shuffle(shuffled.begin(), shuffled.end(), *QRandomGenerator::global());
        QVector<QString> prefs(shuffled.begin(), shuffled.begin() + prefCount);
        app.setPreferences(prefs);

        generated.append(app);
    }

    return generated;
}