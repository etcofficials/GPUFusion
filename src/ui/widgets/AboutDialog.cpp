#include "ui/widgets/AboutDialog.h"

#include "core/Version.h"
#include "ui/Theme.h"

#include <QDialogButtonBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QPixmap>
#include <QVBoxLayout>

namespace gf::ui {

AboutDialog::AboutDialog(QWidget* parent) : QDialog(parent)
{
    setWindowTitle(tr("About %1").arg(QString::fromUtf8(version::kName)));
    const ThemeColors& c = colors();
    const bool dark = c.window.lightness() < 128;

    auto* icon = new QLabel;
    QPixmap pm(QStringLiteral(":/brand/product-256.png"));
    pm.setDevicePixelRatio(4.0);
    icon->setPixmap(pm);
    icon->setFixedSize(64, 64);

    auto* name = new QLabel(QString::fromUtf8(version::kName));
    name->setStyleSheet(QStringLiteral("font-size: 18pt; font-weight: 700; color: %1;").arg(c.text.name()));
    auto* by = new QLabel;
    QPixmap badge(dark ? QStringLiteral(":/brand/by-etc-lab-on-dark.png") : QStringLiteral(":/brand/by-etc-lab-on-light.png"));
    badge.setDevicePixelRatio(badge.height() / 20.0);
    by->setPixmap(badge);
    auto* ver = new QLabel(tr("Version %1").arg(QString::fromLatin1(version::kString)));
    ver->setStyleSheet(QStringLiteral("color: %1;").arg(c.textMuted.name()));

    auto* head = new QVBoxLayout;
    head->setSpacing(4);
    head->addWidget(name);
    head->addWidget(by);
    head->addWidget(ver);
    auto* top = new QHBoxLayout;
    top->setSpacing(16);
    top->addWidget(icon, 0, Qt::AlignTop);
    top->addLayout(head, 1);

    const QString link = QStringLiteral("<a href=\"%1\" style=\"color:%3;\">%2</a>");
    auto* body = new QLabel(
        tr("<p>Windows GPU monitoring, per-program GPU profiles, benchmarks and a measured multi-GPU workload lab.</p>"
           "<p>Developed by <b>ETC LAB</b> — Independent Software Development Studio.<br>%1. Released under the MIT License.</p>"
           "<p>%2 &nbsp;·&nbsp; %3</p>")
            .arg(QString::fromUtf8(version::kCopyright),
                 link.arg(QString::fromLatin1(version::kWebsite), tr("ETC LAB website"), c.accent.name()),
                 link.arg(QString::fromLatin1(version::kRepository), tr("GitHub repository"), c.accent.name())));
    body->setWordWrap(true);
    body->setTextFormat(Qt::RichText);
    body->setOpenExternalLinks(true);
    body->setTextInteractionFlags(Qt::TextBrowserInteraction);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Close);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(24, 22, 24, 16);
    root->setSpacing(14);
    root->addLayout(top);
    root->addWidget(body);
    root->addWidget(buttons);
    setFixedWidth(440);
}

} // namespace gf::ui
