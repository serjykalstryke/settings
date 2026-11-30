// SPDX-FileCopyrightText: 2026 Reion Wong <reionwong@gmail.com>
// SPDX-License-Identifier: BSD-3-Clause

#include <array>

#include "base/i18n.h"
#include "pages/defaultapps/defaultapplications.h"
#include "widgets/card.h"
#include "widgets/listrow.h"
#include "ui/combo_box.h"
#include "window/page.h"
#include "window/pagelist.h"

using namespace nord::ui;
using nord::i18n::tr;

namespace settings {

namespace {

class DefaultAppsPage : public Page
{
public:
    explicit DefaultAppsPage(SettingsWindow& window)
        : Page(window, tr("Default Applications"))
    {
        Card* card = content()->addChild<Card>(Card::Style::List);
        const std::array<const char*, DefaultApplications::KindCount> titles = {tr("Web browser"), tr("Email client"),
                                                                               tr("Terminal"), tr("Video player")};
        for (int kind = 0; kind < DefaultApplications::KindCount; ++kind) {
            ListRow* row = card->addChild<ListRow>(titles[size_t(kind)]);
            row->setInteractive(false);
            nord::ui::ComboBox* box = row->addContent<nord::ui::ComboBox>();
            box->onActivated = [this, kind](int index) {
                m_applications.setDefault(DefaultApplications::Kind(kind), index);
            };
            m_rows[size_t(kind)] = {row, box};
        }
        m_subscription = m_applications.changed.connect([this] { update(); });
        update();
    }

private:
    void update()
    {
        for (int kind = 0; kind < DefaultApplications::KindCount; ++kind) {
            const auto& list = m_applications.applications(DefaultApplications::Kind(kind));
            auto [row, box] = m_rows[size_t(kind)];
            std::vector<std::string> items;
            std::vector<std::string> icons;

            for (const auto& application : list) {
                items.push_back(application.name);
                icons.push_back(application.icon);
            }

            if (items.empty())
                items.emplace_back(tr("None"));

            box->setItems(std::move(items));
            box->setItemIcons(std::move(icons));

            const int index = m_applications.defaultIndex(
                DefaultApplications::Kind(kind));

            box->setCurrentIndex(index >= 0 ? index : 0);
            row->setEnabled(!list.empty());
        }
    }

    DefaultApplications m_applications;
    nord::base::Subscription m_subscription;
    std::array<std::pair<ListRow*, nord::ui::ComboBox*>, DefaultApplications::KindCount> m_rows;
};

} // namespace

static const PageRegistration registration("defaultapps", [](SettingsWindow& window) -> std::unique_ptr<Page> {
    return std::make_unique<DefaultAppsPage>(window);
});

} // namespace settings
