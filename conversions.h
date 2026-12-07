/////////////////////////////////////////////////////////////////////////////
// Name:        conversions.h
// Purpose:     Simple type conversions
// Author:      Jan Buchholz
// Created:     2026-12-01
// Changed:     2026-12-01
/////////////////////////////////////////////////////////////////////////////

#pragma once

#include <QString>

inline QString toQString(const std::string& s) {
    return QString::fromUtf8(s.c_str());
}

inline std::string toStandardString(const QString& s) {
    return s.toUtf8().constData();
}

inline QByteArray toQByteArray(const std::vector<uint8_t>& bytes) {
    return QByteArray(reinterpret_cast<const char*>(bytes.data()),
                      static_cast<int>(bytes.size()));
}
