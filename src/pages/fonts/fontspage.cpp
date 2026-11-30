// SPDX-FileCopyrightText: 2026 Reion Wong <reionwong@gmail.com>
// SPDX-License-Identifier: BSD-3-Clause

#include <algorithm>
#include <array>
#include <cstdio>

#include "base/i18n.h"
#include "base/locale.h"
#include "base/paths.h"
#include "base/settings.h"
#include "base/thread_pool.h"
#include "pages/fonts/fontlist.h"
#include "widgets/card.h"
#include "widgets/listrow.h"
#include "ui/combo_box.h"
#include "ui/application.h"
#include "ui/label.h"
#include "ui/nord_appearance.h"
#include "window/page.h"
#include "window/pagelist.h"

using namespace nord::ui;
using nord::i18n::format;
using nord::i18n::tr;

namespace settings {

namespace {

// ThemeManager's fallback size in cutefish-core.
constexpr int kDefaultSize = 9;
constexpr int kMinimumSize = 7;
constexpr int kMaximumSize = 40;
// The session's language as fontconfig names it, such as "en-US".
std::string languageTag()
{
    std::string name = nord::base::Locale::system().name();
    std::replace(name.begin(), name.end(), '_', '-');
    return name;
}

std::string pointSizeText(double size)
{
    char text[32];
    snprintf(text, sizeof(text), "%g", size);
    // TRANSLATORS: a font size in points, such as "9pt".
    return format(tr("{size}pt"), {{"size", text}});
}

class FontsPage : public Page
{
public:
    explicit FontsPage(SettingsWindow& window)
        : Page(window, tr("Fonts"))
    {
        Card* card = content()->addChild<Card>(Card::Style::List);
        m_general = addRow(card, tr("General font"))->addContent<nord::ui::ComboBox>();
        m_general->onActivated = [this](int index) {
            if (index < 0)
                return;

            applyAppearanceChange(
                saveNordAppearanceFontFamily(
                    index == 0 ? std::string{} :
                    m_general->currentText()));
        };
        m_fixed = addRow(card, tr("Fixed font"))->addContent<nord::ui::ComboBox>();
        m_general->setFontPreview(true);
        m_fixed->setFontPreview(true);
        m_fixed->onActivated = [this](int index) {
            if (index < 0)
                return;

            applyAppearanceChange(
                saveNordAppearanceFixedFontFamily(
                    index == 0 ? std::string{} :
                    m_fixed->currentText()));
        };

        m_size = addRow(card, tr("Font size"))
            ->addContent<ComboBox>();

        m_size->onActivated = [this](int index) {
            const int size = index + kMinimumSize;

            if (index >= 0 && size <= kMaximumSize)
                applyAppearanceChange(
                    saveNordAppearanceFontPointSize(size));
        };

        m_hinting = addRow(card, tr("Hinting"))
            ->addContent<ComboBox>(
                std::vector<std::string>{
                    tr("System default"),
                    tr("None"),
                    tr("Slight"),
                    tr("Medium"),
                    tr("Full")
                });

        m_hinting->onActivated = [this](int index) {
            if (index < 0 || index > 4)
                return;

            std::optional<FontHinting> preference;

            if (index > 0)
                preference = static_cast<FontHinting>(index - 1);

            applyAppearanceChange(
                saveNordAppearanceHinting(preference));
        };

        m_antialias = addRow(card, tr("Anti-Aliasing"))
            ->addContent<ComboBox>(
                std::vector<std::string>{
                    tr("System default"),
                    tr("Enabled"),
                    tr("Disabled")
                });

        m_antialias->onActivated = [this](int index) {
            if (index < 0 || index > 2)
                return;

            std::optional<bool> preference;

            if (index > 0)
                preference = index == 1;

            applyAppearanceChange(
                saveNordAppearanceAntialias(preference));
        };

        m_error = content()->addChild<Label>();
        m_error->setVisible(false);

        m_subscription =
            Theme::changed().connect([this] { update(); });

        // Wait for Toolkit's bundled font registration
        // before enumerating the available font families.
        if (auto* application = Application::instance())
            (void)application->text();
        update();
        m_scan = nord::base::runInThread([language = languageTag()] { return FontList::scan(language); },
                                             [this](FontList fonts) {
                                                 m_fonts = std::move(fonts);
                                                 update();
                                             });
    }

private:
    static ListRow* addRow(Card* card, const char* text)
    {
        ListRow* row = card->addChild<ListRow>(text);
        row->setInteractive(false);
        row->setSeparatorVisible(false);
        return row;
    }

    static int indexOf(const std::vector<std::string>& names, const std::string& name)
    {
        const auto it = std::find(names.begin(), names.end(), name);
        return it == names.end() ? -1 : int(it - names.begin());
    }

    void applyAppearanceChange(bool saved)
    {
        if (saved) {
            m_error->setVisible(false);
            Theme::setCurrent(loadNordAppearance());
        } else {
            m_error->setText(
                tr("Unable to save font preferences."));
            m_error->setVisible(true);
        }

        update();
    }

    void updateFamily(
        ComboBox* box,
        const std::vector<std::string>& available,
        const std::string& configured,
        const std::string& defaultLabel)
    {
        auto names = available;

        // Retain a configured family even when the scan
        // has not finished or the font is unavailable.
        if (!configured.empty() &&
            indexOf(names, configured) < 0)
            names.push_back(configured);

        names.insert(names.begin(), defaultLabel);

        const int index = configured.empty()
            ? 0 : indexOf(names, configured);

        if (box->items() != names)
            box->setItems(std::move(names));

        box->setCurrentIndex(index);
    }

    void update()
    {
        const Theme& theme = Theme::baseTheme();

        const nord::base::Settings preferences(
            nordAppearancePath());

        const auto defaults = makeBuiltinTheme(
            builtinThemeId(theme), theme.darkMode);

        const std::string defaultFamily =
            defaults.fontFamily.empty()
                ? tr("System default")
                : format(tr("Theme default ({family})"),
                         {{"family", defaults.fontFamily}});

        updateFamily(
            m_general,
            m_fonts.general,
            preferences.stringValue("FontFamily"),
            defaultFamily);

        updateFamily(
            m_fixed,
            m_fonts.fixed,
            preferences.stringValue("FixedFontFamily"),
            tr("System default"));

        std::vector<std::string> sizes;
        int index = -1;

        for (int option = kMinimumSize;
             option <= kMaximumSize; ++option) {

            if (option == theme.fontPointSize)
                index = int(sizes.size());

            sizes.push_back(option == kDefaultSize
                ? format(tr("{size} (Default)"),
                    {{"size", pointSizeText(option)}})
                : pointSizeText(option));
        }

        // Retain fractional sizes configured externally.
        if (index < 0) {
            index = int(sizes.size());
            sizes.push_back(
                pointSizeText(theme.fontPointSize));
        }

        if (m_size->items() != sizes)
            m_size->setItems(std::move(sizes));

        m_size->setCurrentIndex(index);

        m_hinting->setCurrentIndex(
            theme.fontHinting
                ? int(*theme.fontHinting) + 1
                : 0);

        m_antialias->setCurrentIndex(
            !theme.fontAntialias.has_value()
                ? 0
                : *theme.fontAntialias ? 1 : 2);
    }



    nord::base::Subscription m_subscription;
    nord::base::Job m_scan;
    FontList m_fonts;
    nord::ui::ComboBox* m_general;
    nord::ui::ComboBox* m_fixed;
    nord::ui::ComboBox* m_size;
    ComboBox* m_hinting;
    ComboBox* m_antialias;
    Label* m_error = nullptr;
};

} // namespace

static const PageRegistration registration("fonts", [](SettingsWindow& window) -> std::unique_ptr<Page> {
    return std::make_unique<FontsPage>(window);
});

} // namespace settings
