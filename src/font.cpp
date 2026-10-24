#include "./libs/font.h"

Font::Font() {}

QFont Font::initFont(int size, int weight = -1) {
    // Il font viene caricato una sola volta, non a ogni chiamata
    static const QString family = []() {
        int id = QFontDatabase::addApplicationFont(":/res/fonts/Inter-VariableFont_opsz,wght.ttf");
        if (id < 0)
            return QString();
        const QStringList families = QFontDatabase::applicationFontFamilies(id);
        return families.isEmpty() ? QString() : families.first();
    }();
    QFont font(family, size, weight);
    return font;
}
