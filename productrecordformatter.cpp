#include "productrecordformatter.h"

#include "filefieldformatter.h"

static const int categoryIdLength = 2;

QString ProductRecordFormatter::amountText(double value, bool isPercentage)
{
    if (isPercentage)
        return FileFieldFormatter::quantity(value) + "%";
    return FileFieldFormatter::money(value);
}

QString ProductRecordFormatter::line(const Product& product)
{
    QString categoryId = product.categoryId;
    if (categoryId.isEmpty())
        categoryId = product.barcode.left(categoryIdLength);

    QString barcodeFilePath = product.barcodeFilePath;
    if (barcodeFilePath.trimmed().isEmpty())
        barcodeFilePath = "barcodes/" + product.barcode + ".png";

    QString cleanedName = product.name;
    cleanedName.replace(QChar('#'), QChar(' '));
    cleanedName = cleanedName.simplified();

    QStringList fields;
    fields << product.productId
        << product.barcode
        << categoryId
        << product.acronym
        << cleanedName
        << product.measurementUnit
        << FileFieldFormatter::money(product.unitPrice)
        << amountText(product.taxValue, product.taxIsPercentage)
        << amountText(product.discountValue, product.discountIsPercentage)
        << FileFieldFormatter::quantity(product.availableQuantity)
        << barcodeFilePath;
    return FileFieldFormatter::lineWithEndMarker(fields);
}
