#include "productlineparser.h"

#include "orderconstants.h"

static const int categoryIdLength = 2;

bool ProductLineParser::isMeasurementUnit(const QString& token)
{
    const QString lowerCaseToken = token.toLower();
    return lowerCaseToken == OrderConstants::measurementUnitCount
        || lowerCaseToken == OrderConstants::measurementUnitWeight;
}

bool ProductLineParser::readAmount(const QString& token, double& value, bool& isPercentage)
{
    QString numberText = token.trimmed();
    isPercentage = numberText.endsWith(QChar('%'));
    if (isPercentage)
        numberText.chop(1);

    bool conversionWorked = false;
    value = numberText.toDouble(&conversionWorked);
    return conversionWorked;
}

bool ProductLineParser::hasValidNumbers(const QStringList& tokens, int firstTokenIndex)
{
    double ignoredValue = 0.0;
    bool ignoredIsPercentage = false;
    if (!readAmount(tokens[firstTokenIndex], ignoredValue, ignoredIsPercentage) || ignoredIsPercentage)
        return false;
    if (!readAmount(tokens[firstTokenIndex + 1], ignoredValue, ignoredIsPercentage))
        return false;
    if (!readAmount(tokens[firstTokenIndex + 2], ignoredValue, ignoredIsPercentage))
        return false;
    if (!readAmount(tokens[firstTokenIndex + 3], ignoredValue, ignoredIsPercentage) || ignoredIsPercentage)
        return false;
    return true;
}

bool ProductLineParser::hasCategoryToken(const QStringList& tokens)
{
    if (tokens.size() < 4)
        return false;

    const QString& candidate = tokens[2];
    if (candidate.size() != categoryIdLength)
        return false;
    for (const QChar character : candidate) {
        if (!character.isDigit())
            return false;
    }
    return tokens[1].startsWith(candidate);
}

bool ProductLineParser::parseLine(const QString& rawLine, Product& product)
{
    QString lineWithoutEndMarker = rawLine.trimmed();
    if (lineWithoutEndMarker.endsWith('#'))
        lineWithoutEndMarker.chop(1);

    const QStringList tokens = lineWithoutEndMarker.trimmed().split(' ', Qt::SkipEmptyParts);

    const bool categoryIsPresent = hasCategoryToken(tokens);
    int leadingTokenCount = 3;
    if (categoryIsPresent)
        leadingTokenCount = 4;

    const int numberTokenCount = 4;
    const int minimumTokenCount = leadingTokenCount + 1 + 1 + numberTokenCount + 1;
    if (tokens.size() < minimumTokenCount)
        return false;

    int unitTokenIndex = -1;
    for (int index = leadingTokenCount + 1; index + numberTokenCount + 1 < tokens.size(); ++index) {
        if (isMeasurementUnit(tokens[index]) && hasValidNumbers(tokens, index + 1)) {
            unitTokenIndex = index;
            break;
        }
    }
    if (unitTokenIndex < 0)
        return false;

    product.productId = tokens[0];
    product.barcode = tokens[1];
    if (categoryIsPresent) {
        product.categoryId = tokens[2];
        product.acronym = tokens[3];
    }
    else {
        product.categoryId = tokens[1].left(categoryIdLength);
        product.acronym = tokens[2];
    }
    product.name = tokens.mid(leadingTokenCount, unitTokenIndex - leadingTokenCount).join(' ');
    product.measurementUnit = tokens[unitTokenIndex].toLower();
    product.unitPrice = tokens[unitTokenIndex + 1].toDouble();
    readAmount(tokens[unitTokenIndex + 2], product.taxValue, product.taxIsPercentage);
    readAmount(tokens[unitTokenIndex + 3], product.discountValue, product.discountIsPercentage);
    product.availableQuantity = tokens[unitTokenIndex + 4].toDouble();
    product.barcodeFilePath = tokens.mid(unitTokenIndex + numberTokenCount + 1).join(' ');
    return true;
}
