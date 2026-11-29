#pragma once

#include "product.h"

#include <QString>
#include <QStringList>

class ProductLineParser {
public:
    static bool parseLine(const QString& rawLine, Product& product);

private:
    static bool isMeasurementUnit(const QString& token);
    static bool readAmount(const QString& token, double& value, bool& isPercentage);
    static bool hasValidNumbers(const QStringList& tokens, int firstTokenIndex);
    static bool hasCategoryToken(const QStringList& tokens);
};
