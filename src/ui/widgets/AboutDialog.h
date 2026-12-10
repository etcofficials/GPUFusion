#pragma once

#include <QDialog>

namespace gf::ui {

// "About GPUFusion": product identity, version, ETC LAB, licence and links (BRAND_GUIDELINES §8).
class AboutDialog : public QDialog {
    Q_OBJECT
public:
    explicit AboutDialog(QWidget* parent = nullptr);
};

} // namespace gf::ui
