#pragma once

#include <QVector>
#include "models/Applicant.h"

class DataGenerator {
public:
    static QVector<Applicant> generate(int count);
};