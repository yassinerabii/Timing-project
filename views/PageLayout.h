#pragma once
#include <QVBoxLayout>

inline QVBoxLayout *pageLayout(QWidget *page) {
    auto layout = new QVBoxLayout(page);
    layout->setContentsMargins(22,21,22,22);
    layout->setSpacing(12);
    return layout;
}