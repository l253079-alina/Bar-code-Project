#pragma once

#include "standardnames.h"

#include <QString>

inline double roundToPaisa(double amount)
{
    return floor(amount * 100.0 + 0.5) / 100.0;
}

struct Product {
    QString productId;
    QString barcode;
    QString categoryId;
    QString acronym;
    QString name;
    QString measurementUnit;
    double unitPrice = 0.0;
    double taxValue = 0.0;
    bool taxIsPercentage = true;
    double discountValue = 0.0;
    bool discountIsPercentage = false;
    double availableQuantity = 0.0;
    QString barcodeFilePath;

    double taxAmountForPrice(double price) const
    {
        double taxAmount = taxValue;
        if (taxIsPercentage)
            taxAmount = price * taxValue / 100.0;
        taxAmount = roundToPaisa(taxAmount);
        if (taxIsPercentage && price <= 0.0)
            taxAmount = 0.0;
        if (taxAmount < 0.0)
            taxAmount = 0.0;
        return taxAmount;
    }

    double discountAmountForPrice(double price) const
    {
        if (price <= 0.0)
            return 0.0;
        double discountAmount = discountValue;
        if (discountIsPercentage)
            discountAmount = price * discountValue / 100.0;
        discountAmount = roundToPaisa(discountAmount);
        if (discountAmount > price)
            discountAmount = price;
        if (discountAmount < 0.0)
            discountAmount = 0.0;
        return discountAmount;
    }

    double taxAmountPerUnit() const
    {
        return taxAmountForPrice(unitPrice);
    }

    double discountAmountPerUnit() const
    {
        return discountAmountForPrice(unitPrice);
    }

    double priceToPayPerUnit() const
    {
        return unitPrice - discountAmountPerUnit() + taxAmountPerUnit();
    }
};
