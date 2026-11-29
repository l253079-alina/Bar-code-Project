#pragma once

#include "product.h"

#include <QString>

class ProductRecordFormatter {
public:
    static QString line(const Product& product);
    static QString amountText(double value, bool isPercentage);
};
