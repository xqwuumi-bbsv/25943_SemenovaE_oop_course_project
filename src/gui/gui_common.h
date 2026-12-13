#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <QApplication>
#include <QMessageBox>
#include <QString>
#include <QRegularExpression>
#include <cmath>
#include <stdexcept>

namespace mealplanner::gui {
    inline QString qstr(const std::string& value) {
        return QString::fromUtf8(value.data(), static_cast<qsizetype>(value.size()));
    }
    inline std::string utf8(const QString& value) { return value.toUtf8().toStdString(); }
    inline void error(QWidget* owner, const std::exception& exception) {
        if (QApplication::instance()) {
            QMessageBox::warning(owner, QStringLiteral("Не удалось выполнить действие"), qstr(exception.what()));
        } else {
            int argc = 1;
            char name[] = "MealPlanner";
            char* argv[] = {name, nullptr};
            QApplication application(argc, argv);
            QMessageBox::warning(nullptr, QStringLiteral("Не удалось открыть приложение"), qstr(exception.what()));
        }
    }
    inline double amount(QString value) {
        value = value.trimmed().replace(',', '.');
        const QRegularExpression fraction(QStringLiteral("^(?:(\\d+)\\s+)?(\\d+)\\s*/\\s*(\\d+)$"));
        const auto match = fraction.match(value);
        double result = 0;
        if (match.hasMatch()) {
            const double denominator = match.captured(3).toDouble();
            if (denominator == 0) throw std::invalid_argument("Знаменатель дроби должен быть больше нуля.");
            result = match.captured(1).toDouble() + match.captured(2).toDouble() / denominator;
        } else {
            bool valid = false;
            result = value.toDouble(&valid);
            if (!valid) throw std::invalid_argument("Количество: укажите число или дробь, например 0,5 или 1/3.");
        }
        if (!std::isfinite(result) || result <= 0) throw std::invalid_argument("Количество должно быть конечным числом больше нуля.");
        return result;
    }
}
