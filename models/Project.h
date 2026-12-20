#pragma once
#include <QStringList>

namespace Project {
inline bool validName(const QString &name, const QStringList &existing) {
    return !name.trimmed().isEmpty() && !existing.contains(name.trimmed(), Qt::CaseInsensitive);
}
}
