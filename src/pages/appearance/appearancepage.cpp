// SPDX-FileCopyrightText: 2026 Reion Wong <reionwong@gmail.com>
// SPDX-License-Identifier: BSD-3-Clause

#include <array>
#include <functional>

#include "base/i18n.h"
#include "cutefish/appearance/appearance.h"
#include "ui/icon.h"
#include "ui/layout.h"
#include "ui/cell_layout.h"
#include "ui/painter.h"
#include "ui/theme.h"
#include "ui/label.h"
#include "ui/nord_appearance.h"
#include "widgets/card.h"
#include "ui/image_selector.h"
#include "widgets/listrow.h"
#include "widgets/metrics.h"
#include "widgets/picture.h"
#include "widgets/rowicon.h"
#include "widgets/sections.h"
#include "window/page.h"
#include "window/pagelist.h"
#include "window/settingswindow.h"

using namespace nord::ui;
using nord::appearance::Appearance;
using nord::i18n::tr;

namespace settings {

namespace {

constexpr std::array<Color, 7> kAccentColors = {accent::blue, accent::red, accent::green, accent::purple,
                                                accent::pink, accent::orange, accent::grey};

// One accent colour: a dot, ringed in its own colour while chosen or pressed.
// The dot is a parallel curve of the ring, so both snap to the same circle
// and the gap is even all round.
class AccentSwatch : public View
{
public:
    explicit AccentSwatch(Color color)
        : m_color(color)
    {
        m_check = addChild<Icon>("check");
    }

    void setChecked(bool checked)
    {
        if (checked == m_checked)
            return;
        m_checked = checked;
        requestLayout();
        requestPaint();
    }

    // The ring sits smallSpacing inside the cell, the dot as much inside the ring.
    SizeF sizeHint() const override
    {
        const double side = 30 + Theme::current().largeSpacing * 2;
        return {side, side};
    }
    bool acceptsPointer() const override { return true; }

    std::function<void()> onClicked;

protected:
    void layout() override
    {
        const Theme& theme = Theme::current();
        const RectF dot = localRect().shrunk(Margins::all(2 * theme.smallSpacing));
        const double size = dot.height * 0.6;
        m_check->setSize(size);
        m_check->setColor(theme.highlightedText);
        m_check->setVisible(m_checked);
        m_check->setGeometry({dot.x + (dot.width - size) / 2, dot.y + (dot.height - size) / 2, size, size});
    }

    void paint(Painter& painter) override
    {
        const Theme& theme = Theme::current();
        const RectF ring = localRect().shrunk(Margins::all(theme.smallSpacing));
        const RoundedShape circle{ring.width / 2, 0, Corners::Circular};
        if (m_checked || m_pressed)
            painter.drawRoundedRect(ring, circle, Color{0, 0, 0, 0}, 3, m_color.withAlpha(m_pressed ? 0.6 : 0.4));
        painter.drawRoundedRect(ring.shrunk(Margins::all(theme.smallSpacing)),
                                {circle.radius, theme.smallSpacing, Corners::Circular}, m_color);
    }

    void pointerPress(const PointerEvent& event) override
    {
        if (event.button != MouseButton::Left)
            return;
        m_pressed = true;
        requestPaint();
    }

    void pointerRelease(const PointerEvent& event) override
    {
        if (!m_pressed)
            return;
        m_pressed = false;
        requestPaint();
        if (localRect().contains(event.position) && onClicked)
            onClicked();
    }

private:
    Color m_color;
    Icon* m_check;
    bool m_checked = false;
    bool m_pressed = false;
};

class ThemePreview : public View
{
public:
    explicit ThemePreview(BuiltinThemeId id)
        : m_id(id)
    {
    }

    SizeF sizeHint() const override
    {
        return {100, 68};
    }

protected:
    void paint(Painter& painter) override
    {
        const auto theme = makeBuiltinTheme(
            m_id, Theme::current().darkMode);

        const auto rect = localRect();

        if (rect.width < 20 || rect.height < 20)
            return;

        painter.fillRoundedRect(
            rect, 5, theme.background);

        // Navigation area.
        painter.fillRoundedRect(
            {4, 4, 22, rect.height - 8},
            3, theme.secondBackground);

        // Selected navigation item.
        painter.fillRoundedRect(
            {7, 15, 16, 8},
            3, theme.highlight);

        // Content area.
        painter.fillRoundedRect(
            {30, 4, rect.width - 34, rect.height - 8},
            4, theme.alternateBackground);

        painter.fillRoundedRect(
            {36, 11, rect.width - 49, 5},
            2, theme.text);

        // Palette samples.
        const double width = (rect.width - 44) / 3;

        const Color samples[] = {
            theme.background,
            theme.secondBackground,
            theme.highlight
        };

        for (int i = 0; i < 3; ++i) {
            painter.drawRoundedRect(
                {35 + i * width, 25, width - 3, 19},
                {3},
                samples[i],
                1,
                theme.disabledText.withAlpha(.35));
        }

        painter.fillRoundedRect(
            {36, 51, rect.width - 54, 5},
            2, theme.disabledText);
    }

private:
    BuiltinThemeId m_id;
};

class AppearancePage : public Page
{
public:
    explicit AppearancePage(SettingsWindow& window)
        : Page(window, tr("Appearance"))
    {
        Section* modes = content()->addChild<Section>(tr("Appearance"));
        Card* modeCard = modes->addChild<Card>();
        RowLayout* tiles = modeCard->addChild<RowLayout>();
        tiles->setSpacing(metrics::tileSpacing);
        // The 100x68 artwork at its own size inside the 4px inset.
        const SizeF preview{108, 76};
        m_light = tiles->addChild<nord::ui::ImageSelector>(dataPath("images/light_mode.svg"), tr("Light"), preview);
        m_light->onClicked = [this] { chooseDarkMode(false); };
        m_dark = tiles->addChild<nord::ui::ImageSelector>(dataPath("images/dark_mode.svg"), tr("Dark"), preview);
        m_dark->onClicked = [this] { chooseDarkMode(true); };
        m_auto = tiles->addChild<nord::ui::ImageSelector>(dataPath("images/auto_mode.svg"), tr("Auto"), preview);
        m_auto->onClicked = [this] {
            applyAppearanceChange(
                saveNordAppearanceMode(
                    NordAppearanceMode::Auto));
        };

        Section* themes =
            content()->addChild<Section>(tr("System theme"));

        Card* themeCard = themes->addChild<Card>();

        const BuiltinThemeId themeIds[] = {
            BuiltinThemeId::Boreal,
            BuiltinThemeId::Arctic,
            BuiltinThemeId::Tundra,
            BuiltinThemeId::Cutefish
        };

        RowLayout* themeRow = nullptr;

        for (int i = 0; i < 4; ++i) {
            if (i % 2 == 0) {
                themeRow = themeCard->addChild<RowLayout>();
                themeRow->setSpacing(metrics::tileSpacing);
            }

            const auto id = themeIds[i];

            for (const auto& definition : builtinThemes()) {
                if (definition.id != id)
                    continue;

                auto* selector =
                    themeRow->addChild<ImageSelector>(
                        std::make_unique<ThemePreview>(id),
                        std::string(definition.name),
                        SizeF{108, 76},
                        3);

                selector->onClicked = [this, id] {
                    applyAppearanceChange(
                        saveNordAppearanceTheme(id));
                };

                m_themes.emplace_back(id, selector);
                break;
            }
        }

        m_error = content()->addChild<Label>();
        m_error->setVisible(false);

        Section* accents = content()->addChild<Section>(tr("Accent color"));
        Card* accentCard = accents->addChild<Card>();
        Row* swatches = accentCard->addChild<Row>();
        // The ring sits smallSpacing inside its cell; it, like a preview's
        // selection ring, starts on the text column.
        LayoutHints swatchHints{.fillWidth = true};
        swatchHints.margins.left = -Theme::current().smallSpacing;
        swatches->setLayoutHints(swatchHints);
        for (size_t i = 0; i < kAccentColors.size(); ++i) {
            AccentSwatch* swatch = swatches->addChild<AccentSwatch>(kAccentColors[i]);
            swatch->onClicked = [this, i] { m_appearance.setAccentColor(int(i)); };
            m_swatches.push_back(swatch);
        }

        Card* links = content()->addChild<Card>(Card::Style::List);
        const std::array<std::tuple<const char*, const char*, Color, const char*>, 3> pages = {
                std::tuple{tr("Fonts"), "fonts.svg", Color::rgb(0xFE8433), "fonts"},
                {tr("Icon Theme"), "icontheme.svg", Color::rgb(0x2EC347), "icontheme"},
                {tr("Cursor Style"), "cursor.svg", Color::rgb(0x3385FF), "cursortheme"}};
        for (const auto& [title, icon, tint, id] : pages) {
            NavigationItem* item = links->addChild<NavigationItem>(title);
            item->setLeading<RowIcon>(icon, tint);
            const std::string page = id;
            item->onClicked = [&window, page] { window.pushPage(page); };
        }

        m_subscription = m_appearance.changed.connect([this] { update(); });
        update();
    }

protected:
    void layout() override
    {
        // The theme follows the service too; its colours decide the checks.
        update();
        Page::layout();
    }

private:
    void chooseDarkMode(bool dark)
    {
        applyAppearanceChange(
            saveNordAppearanceMode(dark));
    }

    void applyAppearanceChange(bool saved)
    {
        if (saved) {
            m_error->setVisible(false);
            Theme::setCurrent(loadNordAppearance());
        } else {
            m_error->setText(
                tr("Unable to save appearance preferences."));
            m_error->setVisible(true);
        }

        update();
    }

    void update()
    {
        const Theme& theme = Theme::baseTheme();

        const auto mode = loadNordAppearanceMode();

        m_light->setChecked(
            mode == NordAppearanceMode::Light);

        m_dark->setChecked(
            mode == NordAppearanceMode::Dark);

        m_auto->setChecked(
            mode == NordAppearanceMode::Auto);

        const auto selected = builtinThemeId(theme);

        for (const auto& [id, selector] : m_themes)
            selector->setChecked(id == selected);

        for (size_t i = 0; i < m_swatches.size(); ++i)
            m_swatches[i]->setChecked(
                theme.highlight == kAccentColors[i]);
    }

    Appearance m_appearance;
    nord::base::Subscription m_subscription;
    nord::ui::ImageSelector* m_light;
    nord::ui::ImageSelector* m_dark;
    nord::ui::ImageSelector* m_auto;
    std::vector<AccentSwatch*> m_swatches;
    std::vector<std::pair<BuiltinThemeId, ImageSelector*>> m_themes;
    Label* m_error = nullptr;
};

} // namespace

static const PageRegistration registration("appearance", [](SettingsWindow& window) -> std::unique_ptr<Page> {
    return std::make_unique<AppearancePage>(window);
});

} // namespace settings
